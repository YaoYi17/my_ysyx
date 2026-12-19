#include "perf.h"
#include <errno.h>

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

// 柔和 256 色终端主题
#define C_RESET   "\033[0m"
#define C_ACCENT  "\033[38;5;74m"      // 冰蓝（主分隔线）
#define C_TITLE   "\033[1;38;5;81m"    // 亮青（主标题）
#define C_SEC     "\033[1;38;5;75m"    // 天蓝（节标题）
#define C_RULE    "\033[38;5;239m"     // 暗钢灰（表格细线）
#define C_LABEL   "\033[38;5;249m"     // 浅银灰（表头与标签）
#define C_TEXT    "\033[38;5;254m"     // 亮白（正文）
#define C_BOLD    "\033[1;38;5;255m"   // 纯白加粗（重点数据）
#define C_MUTED   "\033[38;5;244m"     // 柔和灰（单位、零值、辅助说明）
#define C_GREEN   "\033[1;38;5;114m"   // 薄荷绿（IPC / 通过 / 取指成功）
#define C_AMBER   "\033[1;38;5;221m"   // 暖琥珀（CPI / 中等占比）
#define C_RED     "\033[1;38;5;203m"   // 珊瑚红（主要瓶颈 / 警告）
#define C_STEEL   "\033[38;5;110m"     // 柔和蓝灰（低占比项）
#define C_BAR_BG  "\033[38;5;238m"     // 进度条底槽

static const int kReportWidth = 80;

// 按 Unicode 码点计算终端显示宽度（ASCII & 制表符/符号=1，CJK/全角=2）
static int utf8_display_width(const char *s) {
    int w = 0;
    const unsigned char *p = (const unsigned char *)s;
    while (*p) {
        uint32_t cp = 0;
        if (*p < 0x80) {
            cp = *p++;
        } else if ((*p & 0xE0) == 0xC0 && p[1]) {
            cp = ((*p & 0x1Fu) << 6) | (p[1] & 0x3Fu);
            p += 2;
        } else if ((*p & 0xF0) == 0xE0 && p[1] && p[2]) {
            cp = ((*p & 0x0Fu) << 12) | ((p[1] & 0x3Fu) << 6) | (p[2] & 0x3Fu);
            p += 3;
        } else if ((*p & 0xF8) == 0xF0 && p[1] && p[2] && p[3]) {
            cp = ((*p & 0x07u) << 18) | ((p[1] & 0x3Fu) << 12) |
                 ((p[2] & 0x3Fu) << 6) | (p[3] & 0x3Fu);
            p += 4;
        } else {
            p++;
            continue;
        }
        w += (cp >= 0x2E80u) ? 2 : 1;
    }
    return w;
}

static void print_lpad(const char *color, const char *s, int width) {
    int pad = width - utf8_display_width(s);
    if (color && *color) printf("%s%s%s", color, s, C_RESET);
    else                 printf("%s", s);
    while (pad-- > 0) putchar(' ');
}

static void print_rpad(const char *color, const char *s, int width) {
    int pad = width - utf8_display_width(s);
    while (pad-- > 0) putchar(' ');
    if (color && *color) printf("%s%s%s", color, s, C_RESET);
    else                 printf("%s", s);
}

static void print_repeat(const char *color, const char *unit, int count) {
    if (color && *color) printf("%s", color);
    for (int i = 0; i < count; i++) fputs(unit, stdout);
    if (color && *color) printf("%s", C_RESET);
}

static const char *fmt_u64(uint64_t val) {
    static char bufs[8][32];
    static int idx = 0;
    char *out = bufs[(idx++) & 7];
    char tmp[32];
    int len = snprintf(tmp, sizeof(tmp), "%" PRIu64, val);
    int pos = 0;
    for (int i = 0; i < len; i++) {
        if (i > 0 && (len - i) % 3 == 0) out[pos++] = ',';
        out[pos++] = tmp[i];
    }
    out[pos] = '\0';
    return out;
}

static void print_bar(const char *color, double percent, uint64_t raw_cnt, int width) {
    int filled = (int)(percent / 100.0 * width + 0.5);
    if (filled == 0 && raw_cnt > 0) filled = 1;
    if (filled > width) filled = width;
    printf("%s", color);
    for (int i = 0; i < filled; i++) fputs("█", stdout);
    printf("%s", C_BAR_BG);
    for (int i = filled; i < width; i++) fputs("░", stdout);
    printf("%s", C_RESET);
}

static void print_region_cell(uint64_t cnt, uint64_t cycles) {
    if (cnt == 0) {
        print_rpad(C_MUTED, "-", 11);
        putchar(' ');
        print_rpad(C_MUTED, "-", 8);
    } else {
        char avg_buf[32];
        snprintf(avg_buf, sizeof(avg_buf), "%.2f", (double)cycles / (double)cnt);
        print_rpad(C_TEXT, fmt_u64(cnt), 11);
        putchar(' ');
        print_rpad(C_BOLD, avg_buf, 8);
    }
}

enum {
    IFU_IDLE   = 0,
    IFU_WAIT_R = 1,
    IFU_EXEC   = 2
};

enum {
    LSU_IDLE      = 0,
    LSU_READ_AR   = 1,
    LSU_READ_R    = 2,
    LSU_WRITE_REQ = 3,
    LSU_WRITE_B   = 4
};

enum {
    ICACHE_IDLE   = 0,
    ICACHE_MEM_AR = 1,
    ICACHE_MEM_R  = 2,
    ICACHE_RESP   = 3
};

// 指令分类
enum InstCat {
    CAT_ALU = 0,   // R / I-IMM / LUI / AUIPC
    CAT_LOAD,      // I-LOAD
    CAT_STORE,     // S
    CAT_BRANCH,    // B
    CAT_JUMP,      // JAL / JALR
    CAT_CSR_SYS,   // CSR / ecall / mret / ebreak
    CAT_OTHER,
    CAT_NUM
};

static const char *kCatNames[CAT_NUM] = {
    "运算 (ALU)", "读存 (LOAD)", "写存 (STORE)", "分支 (BRANCH)", "跳转 (JUMP)", "系统 (CSR)", "其他"
};

// 地址空间分桶
enum MemRegion {
    REG_SRAM = 0,
    REG_FLASH,
    REG_PSRAM,
    REG_SDRAM,
    REG_MROM,
    REG_CLINT,
    REG_MMIO,
    REG_NUM
};

static const char *kRegionNames[REG_NUM] = {
    "SRAM", "FLASH", "PSRAM", "SDRAM", "MROM", "CLINT", "MMIO"
};

struct PerfCounters {
    uint64_t total_cycles;
    uint64_t commit_insts;
    uint64_t exu_done_cnt;

    // IFU 取指与停顿原因
    uint64_t ifu_fetch_ok_cnt;
    uint64_t ifu_stall_ar_cycles;
    uint64_t ifu_stall_r_cycles;
    uint64_t ifu_stall_backend_alu_cycles;
    uint64_t ifu_stall_backend_lsu_cycles;

    // 按区域统计 IFU 取指
    uint64_t ifu_reg_cnt[REG_NUM];
    uint64_t ifu_reg_cycles[REG_NUM];

    // 每类指令统计（提交时归因）
    uint64_t inst_cnt[CAT_NUM];
    uint64_t inst_fetch_cycles[CAT_NUM];
    uint64_t inst_exec_cycles[CAT_NUM];

    // 当前正在执行的这条指令的临时累计器
    uint64_t cur_fetch_cycles;
    uint64_t cur_exec_cycles;

    // LSU 读/写统计
    uint64_t lsu_load_cnt;
    uint64_t lsu_load_start_cycles;   // LSU_IDLE 启动拍
    uint64_t lsu_load_bus_cycles;     // LSU_READ_AR + LSU_READ_R
    uint64_t lsu_store_cnt;
    uint64_t lsu_store_start_cycles;  // LSU_IDLE 启动拍
    uint64_t lsu_store_bus_cycles;    // LSU_WRITE_REQ + LSU_WRITE_B

    // 按区域统计 LSU 读/写
    uint64_t lsu_reg_load_cnt[REG_NUM];
    uint64_t lsu_reg_load_cycles[REG_NUM];
    uint64_t lsu_reg_store_cnt[REG_NUM];
    uint64_t lsu_reg_store_cycles[REG_NUM];

    // iCache 统计 (Hit / Miss / Bypass 与分区域 SDRAM TMT)
    uint64_t icache_hit_cnt;
    uint64_t icache_hit_cycles;
    uint64_t icache_miss_cnt;
    uint64_t icache_miss_cycles;
    uint64_t icache_miss_mem_cycles;
    uint64_t icache_bypass_cnt;
    uint64_t icache_bypass_cycles;

    uint64_t icache_reg_hit_cnt[REG_NUM];
    uint64_t icache_reg_hit_cycles[REG_NUM];
    uint64_t icache_reg_miss_cnt[REG_NUM];
    uint64_t icache_reg_miss_cycles[REG_NUM];
    uint64_t icache_reg_miss_mem_cycles[REG_NUM];

    int      icache_cur_type;    // 0=无, 1=Hit, 2=Miss, 3=Bypass
    int      icache_cur_region;
    uint64_t icache_cur_cyc;
    uint64_t icache_cur_mem_cyc;
};

static PerfCounters perf = {};

// ==================== 二进制取指 PC Trace 导出（供 cachesim 使用） ====================
static constexpr size_t kPcTraceBufCap = 65536; // 256 KB 缓冲，几乎零仿真开销
static FILE     *pc_trace_fp    = nullptr;
static uint32_t  pc_trace_buf[kPcTraceBufCap];
static size_t    pc_trace_len   = 0;
static uint64_t  pc_trace_total = 0;
static char      pc_trace_path[512] = "";

static void pc_trace_flush_buf(void) {
    if (pc_trace_fp && pc_trace_len > 0) {
        fwrite(pc_trace_buf, sizeof(uint32_t), pc_trace_len, pc_trace_fp);
        pc_trace_len = 0;
    }
}

static inline void pc_trace_push(uint32_t pc) {
    if (!pc_trace_fp) return;
    pc_trace_buf[pc_trace_len++] = pc;
    pc_trace_total++;
    if (pc_trace_len >= kPcTraceBufCap) {
        pc_trace_flush_buf();
    }
}

void perf_trace_open(const char *path) {
    if (!path || !*path) return;
    if (pc_trace_fp) perf_trace_close();
    pc_trace_fp = fopen(path, "wb");
    if (!pc_trace_fp) {
        fprintf(stderr, "[PCTrace] Failed to open '%s' for writing: %s\n", path, strerror(errno));
        return;
    }
    pc_trace_len   = 0;
    pc_trace_total = 0;
    snprintf(pc_trace_path, sizeof(pc_trace_path), "%s", path);
    printf("[PCTrace] Recording binary IFU fetch trace to: %s\n", pc_trace_path);
}

void perf_trace_close(void) {
    if (!pc_trace_fp) return;
    pc_trace_flush_buf();
    fclose(pc_trace_fp);
    pc_trace_fp = nullptr;
    double mb = (double)(pc_trace_total * sizeof(uint32_t)) / (1024.0 * 1024.0);
    printf("[PCTrace] Saved %" PRIu64 " fetches (%.2f MB) to %s\n",
           pc_trace_total, mb, pc_trace_path);
}

// ==================== 二进制 LSU mtrace 导出（供 cachesim dCache 使用） ====================
struct MtraceRec {
    uint32_t addr;
    uint32_t flags; // bit0: 1=write, 0=read
};

static constexpr size_t kMtraceBufCap = 32768; // 256 KB 缓冲
static FILE     *mtrace_fp    = nullptr;
static MtraceRec mtrace_buf[kMtraceBufCap];
static size_t    mtrace_len   = 0;
static uint64_t  mtrace_total = 0;
static char      mtrace_path[512] = "";

static void mtrace_flush_buf(void) {
    if (mtrace_fp && mtrace_len > 0) {
        fwrite(mtrace_buf, sizeof(MtraceRec), mtrace_len, mtrace_fp);
        mtrace_len = 0;
    }
}

static inline void mtrace_push(uint32_t addr, bool is_write) {
    if (!mtrace_fp) return;
    mtrace_buf[mtrace_len++] = { addr, is_write ? 1u : 0u };
    mtrace_total++;
    if (mtrace_len >= kMtraceBufCap) {
        mtrace_flush_buf();
    }
}

void perf_mtrace_open(const char *path) {
    if (!path || !*path) return;
    if (mtrace_fp) perf_mtrace_close();
    mtrace_fp = fopen(path, "wb");
    if (!mtrace_fp) {
        fprintf(stderr, "[MTrace] Failed to open '%s': %s\n", path, strerror(errno));
        return;
    }
    mtrace_len   = 0;
    mtrace_total = 0;
    snprintf(mtrace_path, sizeof(mtrace_path), "%s", path);
    printf("[MTrace] Recording binary LSU mtrace to: %s\n", mtrace_path);
}

void perf_mtrace_close(void) {
    if (!mtrace_fp) return;
    mtrace_flush_buf();
    fclose(mtrace_fp);
    mtrace_fp = nullptr;
    double mb = (double)(mtrace_total * sizeof(MtraceRec)) / (1024.0 * 1024.0);
    printf("[MTrace] Saved %" PRIu64 " mem ops (%.2f MB) to %s\n",
           mtrace_total, mb, mtrace_path);
}

static inline double safe_div(uint64_t num, uint64_t den) {
    return (den > 0) ? ((double)num / (double)den) : 0.0;
}

static inline double pct(uint64_t part, uint64_t total) {
    return safe_div(part, total) * 100.0;
}

static inline InstCat classify_inst(uint32_t inst) {
    uint32_t opcode = inst & 0x7fu;
    switch (opcode) {
        case 0x33: // OP_R
        case 0x13: // OP_I_IMM
        case 0x37: // OP_U_LUI
        case 0x17: // OP_U_AUIPC
            return CAT_ALU;
        case 0x03: // OP_I_LOAD
            return CAT_LOAD;
        case 0x23: // OP_S
            return CAT_STORE;
        case 0x63: // OP_B
            return CAT_BRANCH;
        case 0x6f: // OP_J (JAL)
        case 0x67: // OP_I_JALR
            return CAT_JUMP;
        case 0x73: // OP_SYSTEM
            return CAT_CSR_SYS;
        default:
            return CAT_OTHER;
    }
}

static inline MemRegion classify_region(uint32_t addr) {
    if (addr >= 0x0f000000u && addr <= 0x0fffffffu) return REG_SRAM;
    if (addr >= 0x30000000u && addr <= 0x3fffffffu) return REG_FLASH;
    if (addr >= 0x80000000u && addr <= 0x9fffffffu) return REG_PSRAM;
    if (addr >= 0xa0000000u && addr <= 0xbfffffffu) return REG_SDRAM;
    if (addr >= 0x20000000u && addr <= 0x20000fffu) return REG_MROM;
    if (addr >= 0x02000000u && addr <= 0x0200ffffu) return REG_CLINT;
    return REG_MMIO;
}

void perf_reset(void) {
    memset(&perf, 0, sizeof(perf));
}

void perf_on_ifu_tick(
    int state,
    bool ar_fire,
    bool r_fire,
    bool inst_done,
    uint32_t inst,
    uint32_t pc
) {
    (void)ar_fire;
    perf.total_cycles++;

    MemRegion pc_reg = classify_region(pc);

    switch (state) {
        case IFU_IDLE:
            perf.ifu_stall_ar_cycles++;
            perf.cur_fetch_cycles++;
            perf.ifu_reg_cycles[pc_reg]++;
            break;

        case IFU_WAIT_R:
            perf.cur_fetch_cycles++;
            perf.ifu_reg_cycles[pc_reg]++;
            if (r_fire) {
                perf.ifu_fetch_ok_cnt++;
                perf.ifu_reg_cnt[pc_reg]++;
                pc_trace_push(pc);
            } else {
                perf.ifu_stall_r_cycles++;
            }
            break;

        case IFU_EXEC: {
            InstCat cat = classify_inst(inst);
            bool is_mem = (cat == CAT_LOAD || cat == CAT_STORE);

            perf.cur_exec_cycles++;
            if (is_mem) {
                perf.ifu_stall_backend_lsu_cycles++;
            } else {
                perf.ifu_stall_backend_alu_cycles++;
            }

            if (inst_done) {
                perf.commit_insts++;
                if (!is_mem) {
                    perf.exu_done_cnt++;
                }
                perf.inst_cnt[cat]++;
                perf.inst_fetch_cycles[cat] += perf.cur_fetch_cycles;
                perf.inst_exec_cycles[cat]  += perf.cur_exec_cycles;
                perf.cur_fetch_cycles = 0;
                perf.cur_exec_cycles  = 0;
            }
            break;
        }

        default:
            break;
    }
}

void perf_on_lsu_tick(
    int lsu_state,
    bool exec_valid,
    bool mem_re,
    bool mem_we,
    bool r_fire,
    bool b_fire,
    uint32_t addr
) {
    MemRegion reg = classify_region(addr);

    switch (lsu_state) {
        case LSU_IDLE:
            if (exec_valid) {
                if (mem_re) {
                    perf.exu_done_cnt++;
                    perf.lsu_load_start_cycles++;
                    perf.lsu_reg_load_cycles[reg]++;
                } else if (mem_we) {
                    perf.exu_done_cnt++;
                    perf.lsu_store_start_cycles++;
                    perf.lsu_reg_store_cycles[reg]++;
                }
            }
            break;

        case LSU_READ_AR:
            perf.lsu_load_bus_cycles++;
            perf.lsu_reg_load_cycles[reg]++;
            break;

        case LSU_READ_R:
            perf.lsu_load_bus_cycles++;
            perf.lsu_reg_load_cycles[reg]++;
            if (r_fire) {
                perf.lsu_load_cnt++;
                perf.lsu_reg_load_cnt[reg]++;
                mtrace_push(addr, false);
            }
            break;

        case LSU_WRITE_REQ:
            perf.lsu_store_bus_cycles++;
            perf.lsu_reg_store_cycles[reg]++;
            break;

        case LSU_WRITE_B:
            perf.lsu_store_bus_cycles++;
            perf.lsu_reg_store_cycles[reg]++;
            if (b_fire) {
                perf.lsu_store_cnt++;
                perf.lsu_reg_store_cnt[reg]++;
                mtrace_push(addr, true);
            }
            break;

        default:
            break;
    }
}

void perf_on_icache_tick(
    int state,
    bool ar_fire,
    bool r_fire,
    bool cacheable,
    bool hit,
    uint32_t araddr
) {
    if (ar_fire) {
        perf.icache_cur_type    = !cacheable ? 3 : (hit ? 1 : 2);
        perf.icache_cur_region  = (int)classify_region(araddr);
        perf.icache_cur_cyc     = 1;
        perf.icache_cur_mem_cyc = 0;
    } else if (perf.icache_cur_type != 0) {
        perf.icache_cur_cyc++;
        if (state == ICACHE_MEM_AR || state == ICACHE_MEM_R) {
            perf.icache_cur_mem_cyc++;
        }
        if (r_fire) {
            int r = perf.icache_cur_region;
            if (perf.icache_cur_type == 1) {
                perf.icache_hit_cnt++;
                perf.icache_hit_cycles += perf.icache_cur_cyc;
                perf.icache_reg_hit_cnt[r]++;
                perf.icache_reg_hit_cycles[r] += perf.icache_cur_cyc;
            } else if (perf.icache_cur_type == 2) {
                perf.icache_miss_cnt++;
                perf.icache_miss_cycles += perf.icache_cur_cyc;
                perf.icache_miss_mem_cycles += perf.icache_cur_mem_cyc;
                perf.icache_reg_miss_cnt[r]++;
                perf.icache_reg_miss_cycles[r] += perf.icache_cur_cyc;
                perf.icache_reg_miss_mem_cycles[r] += perf.icache_cur_mem_cyc;
            } else if (perf.icache_cur_type == 3) {
                perf.icache_bypass_cnt++;
                perf.icache_bypass_cycles += perf.icache_cur_cyc;
            }
            perf.icache_cur_type    = 0;
            perf.icache_cur_cyc     = 0;
            perf.icache_cur_mem_cyc = 0;
        }
    }
}

static void print_ifu_row(const char *dot_color, const char *label, uint64_t cyc, uint64_t total_cyc) {
    double p = pct(cyc, total_cyc);
    printf("  %s●%s ", dot_color, C_RESET);
    print_lpad(C_TEXT, label, 26);
    print_rpad(C_BOLD, fmt_u64(cyc), 14);
    printf(C_MUTED " 拍" C_RESET "  ");
    printf("%s%6.2f%%%s  ", dot_color, p, C_RESET);
    print_bar(dot_color, p, cyc, 20);
    putchar('\n');
}

void perf_print(void) {
    const uint64_t total_cyc  = perf.total_cycles;
    const uint64_t total_inst = perf.commit_insts;

    char ipc_buf[32], cpi_buf[32];
    snprintf(ipc_buf, sizeof(ipc_buf), "%.6f", safe_div(total_inst, total_cyc));
    snprintf(cpi_buf, sizeof(cpi_buf), "%.6f", safe_div(total_cyc, total_inst));

    // ==================== 顶栏与核心概览 ====================
    putchar('\n');
    print_repeat(C_ACCENT, "━", kReportWidth); putchar('\n');
    printf("  ");
    print_lpad(C_TITLE, "性能计数器统计报告", 54);
    print_rpad(C_MUTED, "NPC Performance Report", 24);
    putchar('\n');
    print_repeat(C_ACCENT, "━", kReportWidth); putchar('\n');

    printf("\n  ");
    print_lpad(C_LABEL, "总周期数", 12);
    print_rpad(C_BOLD,  fmt_u64(total_cyc), 14);
    printf("          ");
    print_lpad(C_LABEL, "IPC (每周期指令数)", 20);
    print_rpad(C_GREEN, ipc_buf, 12);
    putchar('\n');

    printf("  ");
    print_lpad(C_LABEL, "已提交指令", 12);
    print_rpad(C_BOLD,  fmt_u64(total_inst), 14);
    printf("          ");
    print_lpad(C_LABEL, "CPI (每指令周期数)", 20);
    print_rpad(C_AMBER, cpi_buf, 12);
    putchar('\n');

    printf("  ");
    print_lpad(C_LABEL, "核心事件", 12);
    printf(C_MUTED "IFU 取指 " C_TEXT "%s" C_MUTED "  ·  "
           "EXU 完成 " C_TEXT "%s" C_MUTED "  ·  "
           "LSU 读 " C_TEXT "%s" C_MUTED " / 写 " C_TEXT "%s" C_RESET "\n",
           fmt_u64(perf.ifu_fetch_ok_cnt),
           fmt_u64(perf.exu_done_cnt),
           fmt_u64(perf.lsu_load_cnt),
           fmt_u64(perf.lsu_store_cnt));

    // ==================== 1. 指令分类与周期分布 ====================
    printf("\n" C_SEC "▸ 1. 指令分类与周期分布" C_RESET "\n");
    printf("  ");
    print_lpad(C_LABEL, "指令类别", 14);
    print_rpad(C_LABEL, "指令数",   14);
    print_rpad(C_LABEL, "指令占比", 10);
    print_rpad(C_LABEL, "总均周期", 10);
    print_rpad(C_LABEL, "取指均值", 10);
    print_rpad(C_LABEL, "执行均值", 10);
    print_rpad(C_LABEL, "周期占比", 10);
    putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    uint64_t sum_cat_inst = 0;
    uint64_t sum_cat_cyc  = 0;
    for (int i = 0; i < CAT_NUM; i++) {
        uint64_t cnt   = perf.inst_cnt[i];
        uint64_t f_cyc = perf.inst_fetch_cycles[i];
        uint64_t e_cyc = perf.inst_exec_cycles[i];
        uint64_t c_sum = f_cyc + e_cyc;
        sum_cat_inst += cnt;
        sum_cat_cyc  += c_sum;
        if (cnt == 0) continue;

        double cyc_p = pct(c_sum, total_cyc);
        const char *p_col = (cyc_p >= 35.0) ? C_RED : (cyc_p >= 20.0) ? C_AMBER : C_TEXT;

        printf("  ");
        print_lpad(C_BOLD, kCatNames[i], 14);
        print_rpad(C_TEXT, fmt_u64(cnt), 14);
        printf(C_TEXT "%9.2f%%" C_BOLD "%10.2f" C_TEXT "%10.2f%10.2f%s%9.2f%%" C_RESET "\n",
               pct(cnt, total_inst),
               safe_div(c_sum, cnt), safe_div(f_cyc, cnt), safe_div(e_cyc, cnt),
               p_col, cyc_p);
    }

    // ==================== 2. IFU 状态与停顿原因 ====================
    const uint64_t ifu_fetch_total = perf.ifu_fetch_ok_cnt + perf.ifu_stall_ar_cycles + perf.ifu_stall_r_cycles;
    const uint64_t ifu_backend_tot = perf.ifu_stall_backend_alu_cycles + perf.ifu_stall_backend_lsu_cycles;
    const uint64_t ifu_stall_tot   = total_cyc - perf.ifu_fetch_ok_cnt;
    const double   wait_r_p        = pct(perf.ifu_stall_r_cycles, total_cyc);

    char stall_badge[48];
    snprintf(stall_badge, sizeof(stall_badge), "未取指占比 %.2f%%", pct(ifu_stall_tot, total_cyc));

    putchar('\n');
    print_lpad(C_SEC,   "▸ 2. IFU 状态与停顿原因分析", 58);
    print_rpad(C_MUTED, stall_badge, 22);
    putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    print_ifu_row(C_GREEN, "取指成功 (R 通道握手)",     perf.ifu_fetch_ok_cnt,             total_cyc);
    print_ifu_row(C_AMBER, "等待 AR 握手 (IFU_IDLE)",    perf.ifu_stall_ar_cycles,          total_cyc);
    print_ifu_row((wait_r_p >= 35.0) ? C_RED : C_AMBER,
                           "等待 R 返回 (IFU_WAIT_R)",   perf.ifu_stall_r_cycles,           total_cyc);
    print_ifu_row(C_STEEL, "后端执行阻塞 (ALU/非访存)",  perf.ifu_stall_backend_alu_cycles, total_cyc);
    print_ifu_row(C_AMBER, "后端访存阻塞 (LSU 读/写)",   perf.ifu_stall_backend_lsu_cycles, total_cyc);

    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');
    printf("  " C_LABEL "阶段汇总    " C_TEXT "取指阶段 " C_TITLE "%.2f%%"
           C_RULE "   │   " C_TEXT "后端阶段 " C_AMBER "%.2f%%" C_RESET "\n",
           pct(ifu_fetch_total, total_cyc), pct(ifu_backend_tot, total_cyc));

    // ==================== 3. LSU 访存延迟统计 ====================
    const uint64_t load_tot_cyc  = perf.lsu_load_start_cycles  + perf.lsu_load_bus_cycles;
    const uint64_t store_tot_cyc = perf.lsu_store_start_cycles + perf.lsu_store_bus_cycles;
    const uint64_t lsu_all_cnt   = perf.lsu_load_cnt + perf.lsu_store_cnt;
    const uint64_t lsu_all_bus   = perf.lsu_load_bus_cycles + perf.lsu_store_bus_cycles;
    const uint64_t lsu_all_tot   = load_tot_cyc + store_tot_cyc;

    printf("\n" C_SEC "▸ 3. LSU 访存延迟统计" C_RESET "\n");
    printf("  ");
    print_lpad(C_LABEL, "访存类型",     18);
    print_rpad(C_LABEL, "次数",         16);
    print_rpad(C_LABEL, "纯总线均耗",   22);
    print_rpad(C_LABEL, "含 IDLE 均耗", 22);
    putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    printf("  "); print_lpad(C_TEXT, "读操作 (Load)", 18);
    print_rpad(C_TEXT, fmt_u64(perf.lsu_load_cnt), 16);
    printf(C_BOLD "%19.2f" C_MUTED " 拍" C_BOLD "%19.2f" C_MUTED " 拍" C_RESET "\n",
           safe_div(perf.lsu_load_bus_cycles, perf.lsu_load_cnt),
           safe_div(load_tot_cyc, perf.lsu_load_cnt));

    printf("  "); print_lpad(C_TEXT, "写操作 (Store)", 18);
    print_rpad(C_TEXT, fmt_u64(perf.lsu_store_cnt), 16);
    printf(C_BOLD "%19.2f" C_MUTED " 拍" C_BOLD "%19.2f" C_MUTED " 拍" C_RESET "\n",
           safe_div(perf.lsu_store_bus_cycles, perf.lsu_store_cnt),
           safe_div(store_tot_cyc, perf.lsu_store_cnt));

    printf("  "); print_lpad(C_TITLE, "访存合计 (All)", 18);
    print_rpad(C_BOLD, fmt_u64(lsu_all_cnt), 16);
    printf(C_TITLE "%19.2f" C_MUTED " 拍" C_TITLE "%19.2f" C_MUTED " 拍" C_RESET "\n",
           safe_div(lsu_all_bus, lsu_all_cnt),
           safe_div(lsu_all_tot, lsu_all_cnt));

    // ==================== 4. 地址空间访存分布 ====================
    printf("\n" C_SEC "▸ 4. 地址空间访存分布 (IFU 取指 & LSU 访存)" C_RESET "\n");
    printf("  ");
    print_lpad(C_LABEL, "存储区域",  9); printf(C_RULE " │ " C_RESET);
    print_rpad(C_LABEL, "IFU 次数", 11); putchar(' ');
    print_rpad(C_LABEL, "IFU 均耗",  8); printf(C_RULE " │ " C_RESET);
    print_rpad(C_LABEL, "读次数",   11); putchar(' ');
    print_rpad(C_LABEL, "读均耗",    8); printf(C_RULE " │ " C_RESET);
    print_rpad(C_LABEL, "写次数",   11); putchar(' ');
    print_rpad(C_LABEL, "写均耗",    8); putchar('\n');

    printf("  ");
    print_repeat(C_RULE, "─", 9);  printf(C_RULE "─┼─" C_RESET);
    print_repeat(C_RULE, "─", 20); printf(C_RULE "─┼─" C_RESET);
    print_repeat(C_RULE, "─", 20); printf(C_RULE "─┼─" C_RESET);
    print_repeat(C_RULE, "─", 20); putchar('\n');

    for (int r = 0; r < REG_NUM; r++) {
        if (perf.ifu_reg_cnt[r] == 0 &&
            perf.lsu_reg_load_cnt[r] == 0 &&
            perf.lsu_reg_store_cnt[r] == 0) {
            continue;
        }
        printf("  ");
        print_lpad(C_BOLD, kRegionNames[r], 9);
        printf(C_RULE " │ " C_RESET);
        print_region_cell(perf.ifu_reg_cnt[r],       perf.ifu_reg_cycles[r]);
        printf(C_RULE " │ " C_RESET);
        print_region_cell(perf.lsu_reg_load_cnt[r],  perf.lsu_reg_load_cycles[r]);
        printf(C_RULE " │ " C_RESET);
        print_region_cell(perf.lsu_reg_store_cnt[r], perf.lsu_reg_store_cycles[r]);
        putchar('\n');
    }
    // ==================== 5. iCache 性能统计 ====================
    const uint64_t ic_cacheable_cnt = perf.icache_hit_cnt + perf.icache_miss_cnt;
    const uint64_t ic_total_cnt     = ic_cacheable_cnt + perf.icache_bypass_cnt;
    const uint64_t ic_total_cyc     = perf.icache_hit_cycles + perf.icache_miss_cycles + perf.icache_bypass_cycles;
    const double   ic_hit_rate      = pct(perf.icache_hit_cnt, ic_cacheable_cnt);
    const double   ic_miss_rate     = pct(perf.icache_miss_cnt, ic_cacheable_cnt);
    const double   ic_hit_time      = safe_div(perf.icache_hit_cycles, perf.icache_hit_cnt);
    const double   ic_miss_avg      = safe_div(perf.icache_miss_cycles, perf.icache_miss_cnt);
    const double   ic_miss_penalty  = (perf.icache_miss_cnt > 0 && perf.icache_hit_cnt > 0) ? (ic_miss_avg - ic_hit_time) : 0.0;
    const double   ic_amat          = safe_div(perf.icache_hit_cycles + perf.icache_miss_cycles, ic_cacheable_cnt);

    if (ic_total_cnt > 0) {
        char hit_badge[48];
        snprintf(hit_badge, sizeof(hit_badge), "命中率 %.2f%%", ic_hit_rate);
        const char *hr_col = (ic_hit_rate >= 80.0) ? C_GREEN : (ic_hit_rate >= 50.0) ? C_AMBER : C_RED;

        putchar('\n');
        print_lpad(C_SEC, "▸ 5. iCache 性能统计 (命中率 & AMAT)", 58);
        print_rpad(hr_col, hit_badge, 22);
        putchar('\n');
        printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

        auto print_ic_row = [&](const char *col, const char *label, uint64_t cnt, uint64_t den, uint64_t cyc) {
            double p = pct(cnt, den);
            printf("  %s●%s ", col, C_RESET);
            print_lpad(C_TEXT, label, 16);
            print_rpad(C_BOLD, fmt_u64(cnt), 12);
            printf(C_MUTED " 次  " C_RESET "%s%6.2f%%%s  " C_BOLD "%6.2f" C_MUTED " 拍  " C_RESET,
                   col, p, C_RESET, safe_div(cyc, cnt));
            print_bar(col, p, cnt, 20);
            putchar('\n');
        };

        print_ic_row(C_GREEN, "命中 (Hit)",    perf.icache_hit_cnt,    ic_cacheable_cnt, perf.icache_hit_cycles);
        print_ic_row(C_RED,   "缺失 (Miss)",   perf.icache_miss_cnt,   ic_cacheable_cnt, perf.icache_miss_cycles);
        print_ic_row(C_STEEL, "旁路 (Bypass)", perf.icache_bypass_cnt, ic_total_cnt,     perf.icache_bypass_cycles);

        printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');
        printf("  " C_LABEL "AMAT 汇总   " C_TEXT "HitTime " C_GREEN "%.2f"
               C_MUTED " · " C_TEXT "MissRate " C_AMBER "%.2f%%"
               C_MUTED " · " C_TEXT "MissPenalty " C_RED "%.2f"
               C_MUTED " · " C_TEXT "AMAT " C_TITLE "%.2f" C_MUTED " 拍" C_RESET "\n",
               ic_hit_time, ic_miss_rate, ic_miss_penalty, ic_amat);
    }

    // ==================== 5.5 理想优化收益估算 (Amdahl) ====================
    if (total_cyc > 0 && total_inst > 0) {
        const uint64_t sd_mem_cnt = perf.lsu_reg_load_cnt[REG_SDRAM] + perf.lsu_reg_store_cnt[REG_SDRAM];
        const uint64_t sd_mem_cyc = perf.lsu_reg_load_cycles[REG_SDRAM] + perf.lsu_reg_store_cycles[REG_SDRAM];

        // 1) 理想 dCache (仅缓存 SDRAM；对比 0拍上界 / 1拍命中 / 2拍命中)
        const double t_dc_0 = (double)(total_cyc - sd_mem_cyc);
        const double t_dc_1 = (double)(total_cyc - sd_mem_cyc + sd_mem_cnt * 1);
        const double t_dc_2 = (double)(total_cyc - sd_mem_cyc + sd_mem_cnt * 2);

        // 2) 理想流水线 (非访存 1 IPC + 当前 iCache 缺失停顿 + 当前 LSU 访存停顿)
        const uint64_t non_mem_insts = total_inst - lsu_all_cnt;
        const uint64_t ic_bypass_extra = (perf.icache_bypass_cycles > perf.icache_bypass_cnt)
                                       ? (perf.icache_bypass_cycles - perf.icache_bypass_cnt) : 0;
        const uint64_t ic_stall_cyc = perf.icache_miss_mem_cycles + ic_bypass_extra;

        const double t_pipe_a = (double)(non_mem_insts + lsu_all_tot + ic_stall_cyc);
        const double t_pipe_b = (double)(non_mem_insts + lsu_all_bus + ic_stall_cyc);

        printf("\n" C_SEC "▸ 理想性能收益估算 (基于当前 256B iCache 实测)" C_RESET "\n");
        printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');
        printf("  " C_LABEL "理想 dCache (SDRAM) " C_TEXT
               "0拍上界 " C_GREEN "%.3fx" C_MUTED " · "
               C_TEXT "1拍命中 " C_GREEN "%.3fx" C_MUTED " · "
               C_TEXT "2拍命中 " C_AMBER "%.3fx" C_MUTED
               " (SDRAM访存占 %.2f%%)\n" C_RESET,
               (double)total_cyc / t_dc_0,
               (double)total_cyc / t_dc_1,
               (double)total_cyc / t_dc_2,
               pct(sd_mem_cyc, total_cyc));
        printf("  " C_LABEL "理想流水线 (1 IPC)  " C_TEXT
               "含IDLE " C_GREEN "%.3fx" C_MUTED " (CPI=%.2f) · "
               C_TEXT "去IDLE " C_GREEN "%.3fx" C_MUTED " (CPI=%.2f)\n" C_RESET,
               (double)total_cyc / t_pipe_a, t_pipe_a / (double)total_inst,
               (double)total_cyc / t_pipe_b, t_pipe_b / (double)total_inst);
    }

    const uint64_t sd_hit_cnt  = perf.icache_reg_hit_cnt[REG_SDRAM];
    const uint64_t sd_hit_cyc  = perf.icache_reg_hit_cycles[REG_SDRAM];
    const uint64_t sd_miss_cnt = perf.icache_reg_miss_cnt[REG_SDRAM];
    const uint64_t sd_miss_cyc = perf.icache_reg_miss_cycles[REG_SDRAM];
    const uint64_t sd_tmt      = perf.icache_reg_miss_mem_cycles[REG_SDRAM];
    if (sd_hit_cnt + sd_miss_cnt > 0) {
        printf("  " C_LABEL "SDRAM 专项  "
                    C_TEXT "Hit=" C_GREEN "%s" C_MUTED "(%.2f拍) · "
                    C_TEXT "Miss=" C_RED "%s" C_MUTED " · "
                    C_TEXT "TMT=" C_BOLD "%s" C_MUTED "拍 · "
                    C_TEXT "AvgMissPenalty=" C_RED "%.4f" C_MUTED "拍 "
                   "(含Hit=%.4f拍)" C_RESET "\n",
                   fmt_u64(sd_hit_cnt), safe_div(sd_hit_cyc, sd_hit_cnt),
                   fmt_u64(sd_miss_cnt), fmt_u64(sd_tmt),
                   safe_div(sd_tmt, sd_miss_cnt),
                   safe_div(sd_miss_cyc, sd_miss_cnt));
    }

    // ==================== 6. 计数器一致性自检 ====================
    const uint64_t sum_ifu_cyc  = ifu_fetch_total + ifu_backend_tot;
    const uint64_t inflight_cyc = perf.cur_fetch_cycles + perf.cur_exec_cycles;
    const bool chk_inst   = (sum_cat_inst == total_inst) &&
                            (perf.ifu_fetch_ok_cnt == total_inst || perf.ifu_fetch_ok_cnt == total_inst + 1);
    const bool chk_exu    = (perf.exu_done_cnt == total_inst);
    const bool chk_lsu    = (perf.inst_cnt[CAT_LOAD]  == perf.lsu_load_cnt) &&
                            (perf.inst_cnt[CAT_STORE] == perf.lsu_store_cnt);
    const bool chk_ifu    = (sum_ifu_cyc == total_cyc);
    const bool chk_cyc    = (sum_cat_cyc + inflight_cyc == total_cyc);
    const bool chk_lsu_c  = (perf.inst_exec_cycles[CAT_LOAD]  == load_tot_cyc) &&
                            (perf.inst_exec_cycles[CAT_STORE] == store_tot_cyc);
    const bool chk_icache = (ic_total_cnt == 0) ||
                            (ic_total_cnt == perf.ifu_fetch_ok_cnt && ic_total_cyc == ifu_fetch_total);
    const int pass_cnt = (int)chk_inst + (int)chk_exu + (int)chk_lsu +
                         (int)chk_ifu + (int)chk_cyc + (int)chk_lsu_c + (int)chk_icache;

    char chk_badge[48];
    snprintf(chk_badge, sizeof(chk_badge), "%s %d/7", (pass_cnt == 7) ? "全部通过" : "存在异常", pass_cnt);

    putchar('\n');
    print_lpad(C_SEC, "▸ 6. 计数器一致性自检", 58);
    print_rpad((pass_cnt == 7) ? C_GREEN : C_RED, chk_badge, 22);putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    printf("  %s%s%s ", chk_inst ? C_GREEN : C_RED, chk_inst ? "✓" : "✗", C_RESET);
    print_lpad(C_TEXT, "指令计数", 10);
    printf(C_MUTED "分类=%s · 提交=%s · IFU=%s (末条 ebreak 差值 %+" PRId64 ")" C_RESET "\n",
           fmt_u64(sum_cat_inst), fmt_u64(total_inst), fmt_u64(perf.ifu_fetch_ok_cnt),
           (int64_t)perf.ifu_fetch_ok_cnt - (int64_t)total_inst);

    printf("  %s%s%s ", chk_exu ? C_GREEN : C_RED, chk_exu ? "✓" : "✗", C_RESET);
    print_lpad(C_TEXT, "EXU 计数", 10);
    printf(C_MUTED "EXU=%s vs 提交=%s" C_RESET "\n",
           fmt_u64(perf.exu_done_cnt), fmt_u64(total_inst));

    printf("  %s%s%s ", chk_lsu ? C_GREEN : C_RED, chk_lsu ? "✓" : "✗", C_RESET);
    print_lpad(C_TEXT, "LSU 计数", 10);
    printf(C_MUTED "译码(读=%s, 写=%s) vs LSU(读=%s, 写=%s)" C_RESET "\n",
           fmt_u64(perf.inst_cnt[CAT_LOAD]), fmt_u64(perf.inst_cnt[CAT_STORE]),
           fmt_u64(perf.lsu_load_cnt), fmt_u64(perf.lsu_store_cnt));

    printf("  %s%s%s ", chk_ifu ? C_GREEN : C_RED, chk_ifu ? "✓" : "✗", C_RESET);
    print_lpad(C_TEXT, "IFU 周期", 10);
    printf(C_MUTED "状态之和=%s vs 总周期=%s" C_RESET "\n",
           fmt_u64(sum_ifu_cyc), fmt_u64(total_cyc));

    printf("  %s%s%s ", chk_cyc ? C_GREEN : C_RED, chk_cyc ? "✓" : "✗", C_RESET);
    print_lpad(C_TEXT, "分类周期", 10);
    printf(C_MUTED "分类=%s + 在途=%s vs 总周期=%s" C_RESET "\n",
           fmt_u64(sum_cat_cyc), fmt_u64(inflight_cyc), fmt_u64(total_cyc));

    printf("  %s%s%s ", chk_lsu_c ? C_GREEN : C_RED, chk_lsu_c ? "✓" : "✗", C_RESET);
    print_lpad(C_TEXT, "LSU 周期", 10);
    printf(C_MUTED "译码执行(读=%s, 写=%s) vs LSU(读=%s, 写=%s)" C_RESET "\n",
           fmt_u64(perf.inst_exec_cycles[CAT_LOAD]), fmt_u64(perf.inst_exec_cycles[CAT_STORE]),
           fmt_u64(load_tot_cyc), fmt_u64(store_tot_cyc));

    printf("  %s%s%s ", chk_icache ? C_GREEN : C_RED, chk_icache ? "✓" : "✗", C_RESET);
    print_lpad(C_TEXT, "iCache 计数", 10);
    printf(C_MUTED "访问=%s (周期=%s) vs IFU=%s (周期=%s)" C_RESET "\n",
           fmt_u64(ic_total_cnt), fmt_u64(ic_total_cyc),
           fmt_u64(perf.ifu_fetch_ok_cnt), fmt_u64(ifu_fetch_total));

    print_repeat(C_ACCENT, "━", kReportWidth); putchar('\n');
}