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
#define C_GREEN   "\033[1;38;5;114m"   // 薄荷绿（IPC / 通过 / 推进）
#define C_AMBER   "\033[1;38;5;221m"   // 暖琥珀（CPI / 中等占比）
#define C_RED     "\033[1;38;5;203m"   // 珊瑚红（主要瓶颈 / 冲刷 / 警告）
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
    IFU_IDLE = 0,
    IFU_BUSY = 1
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

enum {
    ARB_IDLE = 0,
    ARB_M0   = 1,
    ARB_M1   = 2
};

// Flush 来源编码（与 ysyx_25110285.v 中的 dbg_flush_cause 严格对应）
enum FlushCause {
    FLUSH_NONE   = 0,
    FLUSH_EXC    = 1,
    FLUSH_MRET   = 2,
    FLUSH_BRANCH = 3,
    FLUSH_JAL    = 4,
    FLUSH_JALR   = 5,
    FLUSH_FENCEI = 6,
    FLUSH_EBREAK = 7,
    FLUSH_NUM
};

static const char *kFlushNames[FLUSH_NUM] = {
    "无", "异常 (Exception)", "异常返回 (MRET)", "条件分支 (Branch Taken)",
    "无条件跳转 (JAL)", "间接跳转 (JALR)", "指令同步 (FENCE.I)", "停机断点 (EBREAK)"
};

// ID 级冒险主导原因分类（互斥）
enum HazardKind {
    HAZ_RAW_EX_ALU = 0,   // EX 级非 Load，EX->ID 前递可消
    HAZ_RAW_EX_LOAD,      // EX 级 Load，Load-Use 冒险
    HAZ_RAW_LS_ALU,       // LS 级非 Load，LS->ID 前递可消
    HAZ_RAW_LS_LOAD,      // LS 级 Load，等读存完成
    HAZ_RAW_WB,           // WB 级写回，RF 旁路 / WB->ID 前递可消
    HAZ_CSR,              // CSR / 系统指令序列化
    HAZ_NUM
};

static const char *kHazardNames[HAZ_NUM] = {
    "RAW @ EX (ALU, 可前递)",
    "RAW @ EX (Load-Use)",
    "RAW @ LS (ALU, 可前递)",
    "RAW @ LS (Load 访存中)",
    "RAW @ WB (旁路可消)",
    "CSR / 系统序列化冒险"
};

// Top-Down 气泡溯源分类（WB 级消费气泡的真实出身）
enum BubbleReason {
    BUB_FE_AR = 0,          // 前端: IFU 两拍协议 (IFU_IDLE / AR)
    BUB_FE_ICACHE_MISS,     // 前端: iCache 缺失等待总线回填
    BUB_FE_ICACHE_BYPASS,   // 前端: 不可缓存区 Bypass 取指
    BUB_HAZ_RAW_EX_ALU,     // 数据冒险: RAW @ EX (ALU)
    BUB_HAZ_RAW_EX_LOAD,    // 数据冒险: RAW @ EX (Load-Use)
    BUB_HAZ_RAW_LS_ALU,     // 数据冒险: RAW @ LS (ALU)
    BUB_HAZ_RAW_LS_LOAD,    // 数据冒险: RAW @ LS (Load)
    BUB_HAZ_RAW_WB,         // 数据冒险: RAW @ WB
    BUB_HAZ_CSR,            // 数据冒险: CSR
    BUB_FLUSH_BRANCH,       // 控制冒险: Branch Taken 冲刷惩罚
    BUB_FLUSH_JAL,          // 控制冒险: JAL 冲刷惩罚
    BUB_FLUSH_JALR,         // 控制冒险: JALR 冲刷惩罚
    BUB_FLUSH_SYS,          // 控制冒险: Exception/MRET/FENCE.I/EBREAK 冲刷惩罚
    BUB_LSU_LOAD,           // 后端: LSU 读存阻塞
    BUB_LSU_STORE,          // 后端: LSU 写存阻塞
    BUB_NUM
};

// 指令分类
enum InstCat {
    CAT_ALU = 0,   // R / I-IMM / LUI / AUIPC
    CAT_LOAD,      // I-LOAD
    CAT_STORE,     // S
    CAT_BRANCH,    // B
    CAT_JUMP,      // JAL / JALR
    CAT_CSR_SYS,   // CSR / ecall / mret / ebreak / fence.i
    CAT_OTHER,
    CAT_NUM
};

static const char *kCatNames[CAT_NUM] = {
    "运算 (ALU)", "读存 (LOAD)", "写存 (STORE)", "分支 (BRANCH)", "跳转 (JUMP)", "系统 (CSR/SYS)", "其他"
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
#ifdef NPC_SIM
    "SRAM", "FLASH", "PMEM", "SDRAM", "MROM", "CLINT", "MMIO"
#else
    "SRAM", "FLASH", "PSRAM", "SDRAM", "MROM", "CLINT", "MMIO"
#endif
};

struct PerfCounters {
    // 各独立模块周期（用于同步校验）
    uint64_t total_cycles = 0;   // 由 perf_on_pipe_tick 驱动
    uint64_t ifu_cycles   = 0;
    uint64_t lsu_cycles   = 0;
    uint64_t arb_cycles   = 0;

    uint64_t commit_insts = 0;
    uint64_t inst_cnt[CAT_NUM] = {};

    // ==================== 流水线 Top-Down 气泡追踪 ====================
    uint64_t cpi_commit = 0;
    uint64_t cpi_bubble[BUB_NUM] = {};

    int  tag_id = BUB_FE_AR;
    int  tag_ex = BUB_FE_AR;
    int  tag_ls = BUB_FE_AR;
    int  tag_wb = BUB_FE_AR;
    int  ifu_drop_bub_cause = BUB_FLUSH_SYS;

    // 停机瞬间各级残留指令（用于任意时刻零误差守恒自检）
    bool last_id_valid = false;
    bool last_ex_valid = false;
    bool last_ls_valid = false;
    bool last_wb_valid = false;

    // ==================== 五级流水线状态画像 ====================
    // IDU
    uint64_t id_fire_cnt          = 0;
    uint64_t id_stall_hazard_cyc  = 0; // id_valid && !any_flush && hazard_stall
    uint64_t id_stall_bp_cyc      = 0; // id_valid && !any_flush && !hazard_stall && !id_to_ex_ready
    uint64_t id_flush_cnt         = 0; // id_valid && any_flush
    uint64_t id_bubble_cyc        = 0; // !id_valid

    // ID 冒险细分类（总周期 vs 真正向 EX 注入气泡的有效停顿拍 id_to_ex_ready==1）
    uint64_t haz_total_cyc[HAZ_NUM]  = {};
    uint64_t haz_bubble_cyc[HAZ_NUM] = {};

    // EXU
    uint64_t ex_fire_cnt     = 0; // ex_valid && !ls_flush && ex_to_ls_ready
    uint64_t ex_stall_bp_cyc = 0; // ex_valid && !ls_flush && !ex_to_ls_ready
    uint64_t ex_flush_cnt    = 0; // ex_valid && ls_flush
    uint64_t ex_bubble_cyc   = 0; // !ex_valid

    // LSU (流水级视角)
    uint64_t ls_fire_cnt     = 0; // ls_valid && ls_to_wb_valid (wbu.in_ready==1)
    uint64_t ls_busy_cyc     = 0; // ls_valid && !ls_to_wb_valid
    uint64_t ls_bubble_cyc   = 0; // !ls_valid

    // WBU (流水级视角)
    uint64_t wb_commit_cyc   = 0;
    uint64_t wb_bubble_cyc   = 0;

    // 控制冒险 & 分支统计
    uint64_t flush_total_cnt      = 0;
    uint64_t flush_cause_cnt[FLUSH_NUM] = {};
    uint64_t branch_taken_cnt     = 0;
    uint64_t branch_not_taken_cnt = 0;

    // ==================== IFU 取指与停顿原因 ====================
    uint64_t ifu_fetch_ok_cnt          = 0; // R 通道握手总数（含 drop）
    uint64_t ifu_pass_cnt              = 0; // 有效送入 IDU 的指令数
    uint64_t ifu_drop_cnt              = 0; // 在 IFU 被丢弃的预取数
    uint64_t ifu_stall_ar_cycles       = 0; // IFU_IDLE
    uint64_t ifu_stall_r_cycles        = 0; // IFU_BUSY && !rvalid && !is_drop
    uint64_t ifu_stall_drop_cycles     = 0; // IFU_BUSY && !rvalid &&  is_drop
    uint64_t ifu_stall_backend_cycles  = 0; // IFU_BUSY &&  rvalid && !r_fire

    uint32_t ifu_inflight_pc  = 0;
    bool     ifu_has_inflight = false;

    uint64_t ifu_reg_cnt[REG_NUM]    = {};
    uint64_t ifu_reg_cycles[REG_NUM] = {};

    // ==================== LSU 读/写详细统计 ====================
    uint64_t lsu_load_cnt          = 0;
    uint64_t lsu_load_start_cycles = 0; // LSU_IDLE 启动拍
    uint64_t lsu_load_ar_cycles    = 0; // LSU_READ_AR
    uint64_t lsu_load_r_cycles     = 0; // LSU_READ_R
    uint64_t lsu_store_cnt         = 0;
    uint64_t lsu_store_start_cycles = 0; // LSU_IDLE 启动拍
    uint64_t lsu_store_req_cycles  = 0; // LSU_WRITE_REQ
    uint64_t lsu_store_b_cycles    = 0; // LSU_WRITE_B

    uint64_t lsu_reg_load_cnt[REG_NUM]     = {};
    uint64_t lsu_reg_load_cycles[REG_NUM]  = {};
    uint64_t lsu_reg_store_cnt[REG_NUM]    = {};
    uint64_t lsu_reg_store_cycles[REG_NUM] = {};

    // ==================== iCache 统计（纯净服务延迟，去后端反压） ====================
    int      icache_offset_w = 0;
    int      icache_index_w  = 0;

    uint64_t icache_hit_cnt           = 0;
    uint64_t icache_hit_cycles        = 0;
    uint64_t icache_miss_cnt          = 0;
    uint64_t icache_miss_cycles       = 0;
    uint64_t icache_miss_mem_cycles   = 0;
    uint64_t icache_bypass_cnt        = 0;
    uint64_t icache_bypass_cycles     = 0;
    uint64_t icache_resp_stall_cycles = 0; // S_RESP 中因下游 !rready 滞留的反压拍

    uint64_t icache_reg_hit_cnt[REG_NUM]         = {};
    uint64_t icache_reg_hit_cycles[REG_NUM]      = {};
    uint64_t icache_reg_miss_cnt[REG_NUM]        = {};
    uint64_t icache_reg_miss_cycles[REG_NUM]     = {};
    uint64_t icache_reg_miss_mem_cycles[REG_NUM] = {};

    int      icache_cur_type        = 0; // 0=无, 1=Hit, 2=Miss, 3=Bypass
    int      icache_cur_region      = 0;
    uint64_t icache_cur_service_cyc = 0;
    uint64_t icache_cur_mem_cyc     = 0;
    bool     icache_cur_resp_seen   = false;

    // ==================== AXI 仲裁统计 ====================
    uint64_t arb_idle_cycles       = 0;
    uint64_t arb_m0_busy_cycles    = 0; // iCache 占总线
    uint64_t arb_m1_busy_cycles    = 0; // LSU 占总线
    uint64_t arb_m0_wait_m1_cycles = 0; // iCache 等 LSU
    uint64_t arb_m1_wait_m0_cycles = 0; // LSU 等 iCache
    uint64_t arb_both_req_cycles   = 0; // 空闲同拍双主竞争
};

static PerfCounters perf;

// ==================== 二进制取指 PC Trace 导出（供 cachesim 使用） ====================
static constexpr size_t kPcTraceBufCap = 65536;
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

static constexpr size_t kMtraceBufCap = 32768;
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

// ==================== 二进制分支 btrace 导出（供 branchsim 使用） ====================
struct BtraceHeader {
    char     magic[4];    // "BTRC"
    uint32_t version;     // 1
    uint64_t total_insts; // 已提交总指令数（用于 MPKI / CPI 估算）
};
struct BtraceRec {
    uint32_t pc;
    uint32_t inst;
    uint32_t next_pc;
};
static constexpr size_t kBtraceBufCap = 32768;
static FILE      *btrace_fp           = nullptr;
static BtraceRec  btrace_buf[kBtraceBufCap];
static size_t     btrace_len          = 0;
static uint64_t   btrace_total        = 0;
static uint64_t   btrace_insts        = 0;
static char       btrace_path[512]    = "";
static void btrace_flush_buf(void) {
    if (btrace_fp && btrace_len > 0) {
        fwrite(btrace_buf, sizeof(BtraceRec), btrace_len, btrace_fp);
        btrace_len = 0;
    }
}
static inline void btrace_push(uint32_t pc, uint32_t inst, uint32_t next_pc) {
    if (!btrace_fp) return;
    btrace_insts++;
    uint32_t opcode = inst & 0x7fu;
    if (opcode != 0x63u && opcode != 0x6fu && opcode != 0x67u) return;
    btrace_buf[btrace_len++] = { pc, inst, next_pc };
    btrace_total++;
    if (btrace_len >= kBtraceBufCap) btrace_flush_buf();
}
void perf_btrace_open(const char *path) {
    if (!path || !*path) return;
    if (btrace_fp) perf_btrace_close();
    btrace_fp = fopen(path, "wb");
    if (!btrace_fp) {
        fprintf(stderr, "[BTrace] Failed to open '%s': %s\n", path, strerror(errno));
        return;
    }
    btrace_len = 0; btrace_total = 0; btrace_insts = 0;
    BtraceHeader hdr = { {'B', 'T', 'R', 'C'}, 1u, 0ull };
    fwrite(&hdr, sizeof(BtraceHeader), 1, btrace_fp);
    snprintf(btrace_path, sizeof(btrace_path), "%s", path);
    printf("[BTrace] Recording binary committed branch trace to: %s\n", btrace_path);
}
void perf_btrace_close(void) {
    if (!btrace_fp) return;
    btrace_flush_buf();
    BtraceHeader hdr = { {'B', 'T', 'R', 'C'}, 1u, btrace_insts };
    if (fseek(btrace_fp, 0, SEEK_SET) == 0) {
        fwrite(&hdr, sizeof(BtraceHeader), 1, btrace_fp);
    }
    fclose(btrace_fp);
    btrace_fp = nullptr;
    double mb = (double)(sizeof(BtraceHeader) + btrace_total * sizeof(BtraceRec)) / (1024.0 * 1024.0);
    printf("[BTrace] Saved %" PRIu64 " branches/jumps out of %" PRIu64 " insts (%.2f MB) to %s\n",
           btrace_total, btrace_insts, mb, btrace_path);
}

static inline double safe_div(uint64_t num, uint64_t den) {
    return (den > 0) ? ((double)num / (double)den) : 0.0;
}

static inline double pct(uint64_t part, uint64_t total) {
    return safe_div(part, total) * 100.0;
}

static inline bool is_icache_cacheable(uint32_t addr) {
    uint32_t r = addr >> 28;
    return (r == 0x3u) || (r == 0x8u) || (r == 0x9u) || (r == 0xau) || (r == 0xbu);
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
        case 0x0f: // OP_FENCE / FENCE.I
            return CAT_CSR_SYS;
        default:
            return CAT_OTHER;
    }
}

static inline MemRegion classify_region(uint32_t addr) {
#ifdef NPC_SIM
    if ((addr & ~0x7u) == 0xa0000048u) return REG_MMIO; // NPC_SIM RTC
#endif
    if (addr >= 0x0f000000u && addr <= 0x0fffffffu) return REG_SRAM;
    if (addr >= 0x30000000u && addr <= 0x3fffffffu) return REG_FLASH;
    if (addr >= 0x80000000u && addr <= 0x9fffffffu) return REG_PSRAM;
    if (addr >= 0xa0000000u && addr <= 0xbfffffffu) return REG_SDRAM;
    if (addr >= 0x20000000u && addr <= 0x20000fffu) return REG_MROM;
    if (addr >= 0x02000000u && addr <= 0x0200ffffu) return REG_CLINT;
    return REG_MMIO;
}

static inline HazardKind classify_hazard(
    bool csr_hazard,
    bool raw_ex, bool ex_is_load,
    bool raw_ls, bool ls_is_load,
    bool raw_wb
) {
    if (csr_hazard) return HAZ_CSR;
    if (raw_ex)     return ex_is_load ? HAZ_RAW_EX_LOAD : HAZ_RAW_EX_ALU;
    if (raw_ls)     return ls_is_load ? HAZ_RAW_LS_LOAD : HAZ_RAW_LS_ALU;
    (void)raw_wb;
    return HAZ_RAW_WB;
}

static inline int hazard_to_bubble(HazardKind h) {
    switch (h) {
        case HAZ_RAW_EX_ALU:  return BUB_HAZ_RAW_EX_ALU;
        case HAZ_RAW_EX_LOAD: return BUB_HAZ_RAW_EX_LOAD;
        case HAZ_RAW_LS_ALU:  return BUB_HAZ_RAW_LS_ALU;
        case HAZ_RAW_LS_LOAD: return BUB_HAZ_RAW_LS_LOAD;
        case HAZ_RAW_WB:      return BUB_HAZ_RAW_WB;
        case HAZ_CSR:
        default:              return BUB_HAZ_CSR;
    }
}

static inline int flush_to_bubble(int flush_cause) {
    switch (flush_cause) {
        case FLUSH_BRANCH: return BUB_FLUSH_BRANCH;
        case FLUSH_JAL:    return BUB_FLUSH_JAL;
        case FLUSH_JALR:   return BUB_FLUSH_JALR;
        default:           return BUB_FLUSH_SYS;
    }
}

void perf_reset(void) {
    perf = PerfCounters{};
}

void perf_on_commit(uint32_t pc, uint32_t inst, uint32_t next_pc) {
    InstCat cat = classify_inst(inst);
    perf.commit_insts++;
    perf.inst_cnt[cat]++;
    btrace_push(pc, inst, next_pc);
}

void perf_on_pipe_tick(
    bool if_to_id_valid,
    bool if_to_id_ready,
    bool ifu_in_idle,
    bool ifu_drop_resp,
    uint32_t ifu_inflight_pc,

    bool id_valid,
    bool id_hazard_stall,
    bool raw_ex,
    bool ex_is_load,
    bool raw_ls,
    bool ls_is_load,
    bool raw_wb,
    bool csr_hazard,
    bool id_to_ex_valid,
    bool id_to_ex_ready,

    bool ex_valid,
    bool ex_to_ls_ready,

    bool ls_valid,
    bool ls_to_wb_valid,
    bool ls_to_wb_ready,
    bool ls_is_store,
    bool ls_is_branch,
    bool ls_pc_src,
    bool ls_exc_taken,

    bool ls_flush,
    bool ex_flush,
    int flush_cause,

    bool wb_valid
) {
    const bool any_flush = ls_flush || ex_flush;

    perf.total_cycles++;

    // ---- 1. WB 级消费（Top-Down CPI 记账，严格 1 拍 1 桶） ----
    if (wb_valid) {
        perf.cpi_commit++;
        perf.wb_commit_cyc++;
    } else {
        perf.cpi_bubble[perf.tag_wb]++;
        perf.wb_bubble_cyc++;
    }

    // ---- 2. 各流水级状态画像 ----
    // IDU（5 分支严格互斥完备）
    if (!id_valid) {
        perf.id_bubble_cyc++;
    } else if (any_flush) {
        perf.id_flush_cnt++;
    } else if (id_hazard_stall) {
        perf.id_stall_hazard_cyc++;
        HazardKind hk = classify_hazard(csr_hazard, raw_ex, ex_is_load, raw_ls, ls_is_load, raw_wb);
        perf.haz_total_cyc[hk]++;
        if (id_to_ex_ready) {
            perf.haz_bubble_cyc[hk]++;
        }
    } else if (!id_to_ex_ready) {
        perf.id_stall_bp_cyc++;
    } else {
        perf.id_fire_cnt++;
    }

    // EXU（4 分支严格互斥完备）
    if (!ex_valid) {
        perf.ex_bubble_cyc++;
    } else if (ls_flush) {
        perf.ex_flush_cnt++;
    } else if (!ex_to_ls_ready) {
        perf.ex_stall_bp_cyc++;
    } else {
        perf.ex_fire_cnt++;
    }

    // LSU（3 分支严格互斥完备；wbu.in_ready 在 !rst 下恒为 1）
    const bool ls_fire = ls_to_wb_valid && ls_to_wb_ready;
    if (!ls_valid) {
        perf.ls_bubble_cyc++;
    } else if (!ls_fire) {
        perf.ls_busy_cyc++;
    } else {
        perf.ls_fire_cnt++;
    }

    // 分支跳转率 & Flush 原因统计
    if (ls_fire && ls_is_branch && !ls_exc_taken) {
        if (ls_pc_src) perf.branch_taken_cnt++;
        else           perf.branch_not_taken_cnt++;
    }
    if (any_flush) {
        perf.flush_total_cnt++;
        if (flush_cause > FLUSH_NONE && flush_cause < FLUSH_NUM) {
            perf.flush_cause_cnt[flush_cause]++;
        }
    }

    // ---- 3. 气泡标签随流水级传播（严格对照 RTL 次态逻辑） ----
    const int flush_bub = flush_to_bubble(flush_cause);
    if (any_flush) {
        perf.ifu_drop_bub_cause = flush_bub;
    }

    int next_tag_wb = perf.tag_wb;
    int next_tag_ls = perf.tag_ls;
    int next_tag_ex = perf.tag_ex;
    int next_tag_id = perf.tag_id;

    // LS -> WB
    if (!ls_fire) {
        if (ls_valid) {
            next_tag_wb = ls_is_store ? BUB_LSU_STORE : BUB_LSU_LOAD;
        } else {
            next_tag_wb = perf.tag_ls;
        }
    }

    // EX -> LS
    if (ls_flush) {
        next_tag_ls = flush_bub;
    } else if (ex_to_ls_ready && !ex_valid) {
        next_tag_ls = perf.tag_ex;
    }

    // ID -> EX
    if (any_flush) {
        next_tag_ex = flush_bub;
    } else if (id_to_ex_ready && !id_to_ex_valid) {
        if (id_valid) {
            HazardKind hk = classify_hazard(csr_hazard, raw_ex, ex_is_load, raw_ls, ls_is_load, raw_wb);
            next_tag_ex = hazard_to_bubble(hk);
        } else {
            next_tag_ex = perf.tag_id;
        }
    }

    // IF -> ID
    if (any_flush) {
        next_tag_id = flush_bub;
    } else if (if_to_id_ready && !if_to_id_valid) {
        if (ifu_in_idle) {
            next_tag_id = BUB_FE_AR;
        } else if (ifu_drop_resp) {
            next_tag_id = perf.ifu_drop_bub_cause;
        } else {
            next_tag_id = is_icache_cacheable(ifu_inflight_pc) ? BUB_FE_ICACHE_MISS : BUB_FE_ICACHE_BYPASS;
        }
    }

    perf.tag_wb = next_tag_wb;
    perf.tag_ls = next_tag_ls;
    perf.tag_ex = next_tag_ex;
    perf.tag_id = next_tag_id;

    // 同步各级次态 valid（用于停机时零误差守恒自检）
    perf.last_wb_valid = ls_fire;
    perf.last_ls_valid = ls_flush ? false : (ex_to_ls_ready ? ex_valid : ls_valid);
    perf.last_ex_valid = any_flush ? false : (id_to_ex_ready ? id_to_ex_valid : ex_valid);
    perf.last_id_valid = any_flush ? false : (if_to_id_ready ? if_to_id_valid : id_valid);
}

void perf_on_ifu_tick(
    int state,
    bool ar_fire,
    bool r_fire,
    bool is_drop,
    bool rvalid,
    uint32_t pc
) {
    perf.ifu_cycles++;

    switch (state) {
        case IFU_IDLE: {
            MemRegion pc_reg = classify_region(pc);
            perf.ifu_stall_ar_cycles++;
            perf.ifu_reg_cycles[pc_reg]++;
            if (ar_fire) {
                perf.ifu_inflight_pc  = pc;
                perf.ifu_has_inflight = true;
            }
            break;
        }

        case IFU_BUSY: {
            uint32_t fetch_pc = perf.ifu_has_inflight ? perf.ifu_inflight_pc : pc;
            MemRegion fetch_reg = classify_region(fetch_pc);
            perf.ifu_reg_cycles[fetch_reg]++;
            if (r_fire) {
                perf.ifu_fetch_ok_cnt++;
                perf.ifu_reg_cnt[fetch_reg]++;
                pc_trace_push(fetch_pc);
                perf.ifu_has_inflight = false;
                if (is_drop) {
                    perf.ifu_drop_cnt++;
                } else {
                    perf.ifu_pass_cnt++;
                }
            } else if (rvalid) {
                perf.ifu_stall_backend_cycles++;
            } else if (is_drop) {
                perf.ifu_stall_drop_cycles++;
            } else {
                perf.ifu_stall_r_cycles++;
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
    perf.lsu_cycles++;
    MemRegion reg = classify_region(addr);

    switch (lsu_state) {
        case LSU_IDLE:
            if (exec_valid) {
                if (mem_re) {
                    perf.lsu_load_start_cycles++;
                    perf.lsu_reg_load_cycles[reg]++;
                } else if (mem_we) {
                    perf.lsu_store_start_cycles++;
                    perf.lsu_reg_store_cycles[reg]++;
                }
            }
            break;

        case LSU_READ_AR:
            perf.lsu_load_ar_cycles++;
            perf.lsu_reg_load_cycles[reg]++;
            break;

        case LSU_READ_R:
            perf.lsu_load_r_cycles++;
            perf.lsu_reg_load_cycles[reg]++;
            if (r_fire) {
                perf.lsu_load_cnt++;
                perf.lsu_reg_load_cnt[reg]++;
                mtrace_push(addr, false);
            }
            break;

        case LSU_WRITE_REQ:
            perf.lsu_store_req_cycles++;
            perf.lsu_reg_store_cycles[reg]++;
            break;

        case LSU_WRITE_B:
            perf.lsu_store_b_cycles++;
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
    uint32_t araddr,
    int offset_w,
    int index_w
) {
    perf.icache_offset_w = offset_w;
    perf.icache_index_w  = index_w;

    if (ar_fire) {
        perf.icache_cur_type        = !cacheable ? 3 : (hit ? 1 : 2);
        perf.icache_cur_region      = (int)classify_region(araddr);
        perf.icache_cur_service_cyc = 1;
        perf.icache_cur_mem_cyc     = 0;
        perf.icache_cur_resp_seen   = false;
    } else if (perf.icache_cur_type != 0) {
        if (state == ICACHE_MEM_AR || state == ICACHE_MEM_R) {
            perf.icache_cur_service_cyc++;
            perf.icache_cur_mem_cyc++;
        } else if (state == ICACHE_RESP) {
            if (!perf.icache_cur_resp_seen) {
                perf.icache_cur_service_cyc++;
                perf.icache_cur_resp_seen = true;
            } else {
                perf.icache_resp_stall_cycles++;
            }
        }

        if (r_fire) {
            int r = perf.icache_cur_region;
            if (perf.icache_cur_type == 1) {
                perf.icache_hit_cnt++;
                perf.icache_hit_cycles += perf.icache_cur_service_cyc;
                perf.icache_reg_hit_cnt[r]++;
                perf.icache_reg_hit_cycles[r] += perf.icache_cur_service_cyc;
            } else if (perf.icache_cur_type == 2) {
                perf.icache_miss_cnt++;
                perf.icache_miss_cycles += perf.icache_cur_service_cyc;
                perf.icache_miss_mem_cycles += perf.icache_cur_mem_cyc;
                perf.icache_reg_miss_cnt[r]++;
                perf.icache_reg_miss_cycles[r] += perf.icache_cur_service_cyc;
                perf.icache_reg_miss_mem_cycles[r] += perf.icache_cur_mem_cyc;
            } else if (perf.icache_cur_type == 3) {
                perf.icache_bypass_cnt++;
                perf.icache_bypass_cycles += perf.icache_cur_service_cyc;
            }
            perf.icache_cur_type        = 0;
            perf.icache_cur_service_cyc = 0;
            perf.icache_cur_mem_cyc     = 0;
            perf.icache_cur_resp_seen   = false;
        }
    }
}

void perf_on_arb_tick(
    int arb_state,
    bool m0_req,
    bool m1_req,
    bool choose_m1
) {
    perf.arb_cycles++;
    switch (arb_state) {
        case ARB_IDLE:
            perf.arb_idle_cycles++;
            if (m0_req && m1_req) {
                perf.arb_both_req_cycles++;
                if (choose_m1) perf.arb_m0_wait_m1_cycles++;
                else           perf.arb_m1_wait_m0_cycles++;
            }
            break;
        case ARB_M0:
            perf.arb_m0_busy_cycles++;
            if (m1_req) perf.arb_m1_wait_m0_cycles++;
            break;
        case ARB_M1:
            perf.arb_m1_busy_cycles++;
            if (m0_req) perf.arb_m0_wait_m1_cycles++;
            break;
        default:
            break;
    }
}

// ==================== 报告渲染辅助 ====================
static void print_cycle_row(const char *dot_color, const char *label, uint64_t cyc, uint64_t total_cyc) {
    double p = pct(cyc, total_cyc);
    printf("  %s●%s ", dot_color, C_RESET);
    print_lpad(C_TEXT, label, 30);
    print_rpad(C_BOLD, fmt_u64(cyc), 13);
    printf(C_MUTED " 拍" C_RESET "  ");
    printf("%s%6.2f%%%s  ", dot_color, p, C_RESET);
    print_bar(dot_color, p, cyc, 19);
    putchar('\n');
}

static void print_pct_cell(const char *color, uint64_t val, uint64_t total, int width) {
    if (val == 0) {
        print_rpad(C_MUTED, "-", width);
    } else {
        char buf[32];
        snprintf(buf, sizeof(buf), "%.1f%%", pct(val, total));
        print_rpad(color, buf, width);
    }
}

static void print_stage_row(
    const char *name,
    uint64_t adv,
    uint64_t own_stall,
    uint64_t bp_stall,
    uint64_t flushed,
    uint64_t bubble,
    uint64_t total_cyc
) {
    printf("  ");
    print_lpad(C_BOLD, name, 6);
    printf(C_RULE " │ " C_RESET);
    print_pct_cell(C_GREEN, adv,       total_cyc, 8); printf(C_RULE " │ " C_RESET);
    print_pct_cell(C_AMBER, own_stall, total_cyc, 8); printf(C_RULE " │ " C_RESET);
    print_pct_cell(C_STEEL, bp_stall,  total_cyc, 8); printf(C_RULE " │ " C_RESET);
    print_pct_cell(C_RED,   flushed,   total_cyc, 8); printf(C_RULE " │ " C_RESET);
    print_pct_cell(C_MUTED, bubble,    total_cyc, 8); printf(C_RULE " │ " C_RESET);
    print_bar(C_GREEN, pct(adv, total_cyc), adv, 14);
    putchar('\n');
}

void perf_print(void) {
#ifndef NPC_PERF
    return;
#endif
    const uint64_t total_cyc  = perf.total_cycles;
    const uint64_t total_inst = perf.commit_insts;

    char ipc_buf[32], cpi_buf[32];
    snprintf(ipc_buf, sizeof(ipc_buf), "%.6f", safe_div(total_inst, total_cyc));
    snprintf(cpi_buf, sizeof(cpi_buf), "%.6f", safe_div(total_cyc, total_inst));

    const uint64_t total_killed_insts = perf.ifu_drop_cnt + perf.id_flush_cnt + perf.ex_flush_cnt;

    // ==================== 顶栏与核心概览 ====================
    putchar('\n');
    print_repeat(C_ACCENT, "━", kReportWidth); putchar('\n');
    printf("  ");
    print_lpad(C_TITLE, "5 级流水线性能计数器统计报告", 54);
    print_rpad(C_MUTED, "NPC Pipeline Perf Report", 24);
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
    print_lpad(C_LABEL, "流水线概览", 12);
    printf(C_MUTED "IFU 取指 " C_TEXT "%s" C_MUTED " (送出 " C_TEXT "%s" C_MUTED " / 丢弃 " C_TEXT "%s" C_MUTED ") · "
           "冲刷 " C_TEXT "%s" C_MUTED " 次 (废指令 " C_TEXT "%s" C_MUTED ") · "
           "LSU 读 " C_TEXT "%s" C_MUTED " / 写 " C_TEXT "%s" C_RESET "\n",
           fmt_u64(perf.ifu_fetch_ok_cnt),
           fmt_u64(perf.ifu_pass_cnt),
           fmt_u64(perf.ifu_drop_cnt),
           fmt_u64(perf.flush_total_cnt),
           fmt_u64(total_killed_insts),
           fmt_u64(perf.lsu_load_cnt),
           fmt_u64(perf.lsu_store_cnt));

    // ==================== 1. Top-Down CPI 周期分解 ====================
    const uint64_t bub_fe_ar     = perf.cpi_bubble[BUB_FE_AR];
    const uint64_t bub_fe_miss   = perf.cpi_bubble[BUB_FE_ICACHE_MISS];
    const uint64_t bub_fe_bypass = perf.cpi_bubble[BUB_FE_ICACHE_BYPASS];
    const uint64_t bub_fe_tot    = bub_fe_ar + bub_fe_miss + bub_fe_bypass;

    const uint64_t bub_haz_fwd   = perf.cpi_bubble[BUB_HAZ_RAW_EX_ALU]
                                 + perf.cpi_bubble[BUB_HAZ_RAW_LS_ALU]
                                 + perf.cpi_bubble[BUB_HAZ_RAW_WB];
    const uint64_t bub_haz_lu    = perf.cpi_bubble[BUB_HAZ_RAW_EX_LOAD]
                                 + perf.cpi_bubble[BUB_HAZ_RAW_LS_LOAD];
    const uint64_t bub_haz_csr   = perf.cpi_bubble[BUB_HAZ_CSR];
    const uint64_t bub_haz_tot   = bub_haz_fwd + bub_haz_lu + bub_haz_csr;

    const uint64_t bub_fl_br     = perf.cpi_bubble[BUB_FLUSH_BRANCH];
    const uint64_t bub_fl_jmp    = perf.cpi_bubble[BUB_FLUSH_JAL] + perf.cpi_bubble[BUB_FLUSH_JALR];
    const uint64_t bub_fl_sys    = perf.cpi_bubble[BUB_FLUSH_SYS];
    const uint64_t bub_fl_tot    = bub_fl_br + bub_fl_jmp + bub_fl_sys;

    const uint64_t bub_lsu_ld    = perf.cpi_bubble[BUB_LSU_LOAD];
    const uint64_t bub_lsu_st    = perf.cpi_bubble[BUB_LSU_STORE];
    const uint64_t bub_lsu_tot   = bub_lsu_ld + bub_lsu_st;

    const uint64_t cpi_sum_tot   = perf.cpi_commit + bub_fe_tot + bub_haz_tot + bub_fl_tot + bub_lsu_tot;

    char stall_badge[48];
    snprintf(stall_badge, sizeof(stall_badge), "气泡占比 %.2f%%", pct(total_cyc - perf.cpi_commit, total_cyc));

    putchar('\n');
    print_lpad(C_SEC, "▸ 1. Top-Down CPI 周期分解 (WB 提交口气泡溯源)", 58);
    print_rpad(C_MUTED, stall_badge, 22);
    putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    print_cycle_row(C_GREEN, "有效提交 (WB Commit)",            perf.cpi_commit, total_cyc);
    print_cycle_row(pct(bub_fe_ar, total_cyc) >= 25.0 ? C_RED : C_AMBER,
                             "前端: IFU 两拍协议 (IFU_IDLE)",  bub_fe_ar,       total_cyc);
    print_cycle_row(pct(bub_fe_miss, total_cyc) >= 20.0 ? C_RED : C_AMBER,
                             "前端: iCache 缺失等待 (Miss)",    bub_fe_miss,     total_cyc);
    if (bub_fe_bypass > 0) {
        print_cycle_row(C_STEEL, "前端: 不可缓存取指 (Bypass)", bub_fe_bypass,   total_cyc);
    }
    print_cycle_row(pct(bub_haz_tot, total_cyc) >= 20.0 ? C_RED : C_AMBER,
                             "数据冒险: RAW/CSR 停顿气泡",      bub_haz_tot,     total_cyc);
    print_cycle_row(pct(bub_fl_tot, total_cyc) >= 15.0 ? C_RED : C_STEEL,
                             "控制冒险: Flush 冲刷气泡",        bub_fl_tot,      total_cyc);
    print_cycle_row(pct(bub_lsu_ld, total_cyc) >= 20.0 ? C_RED : C_AMBER,
                             "后端: LSU 读存阻塞 (Load)",       bub_lsu_ld,      total_cyc);
    print_cycle_row(pct(bub_lsu_st, total_cyc) >= 20.0 ? C_RED : C_STEEL,
                             "后端: LSU 写存阻塞 (Store)",      bub_lsu_st,      total_cyc);

    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');
    printf("  " C_LABEL "汇总  "
           C_TEXT "提交 " C_GREEN "%.1f%%"
           C_RULE " │ " C_TEXT "前端 " C_AMBER "%.1f%%"
           C_RULE " │ " C_TEXT "数据冒险 " C_AMBER "%.1f%%"
           C_RULE " │ " C_TEXT "冲刷 " C_RED "%.1f%%"
           C_RULE " │ " C_TEXT "访存 " C_TITLE "%.1f%%" C_RESET "\n",
           pct(perf.cpi_commit, total_cyc),
           pct(bub_fe_tot, total_cyc),
           pct(bub_haz_tot, total_cyc),
           pct(bub_fl_tot, total_cyc),
           pct(bub_lsu_tot, total_cyc));

    // ==================== 2. 五级流水线状态画像 ====================
    const uint64_t ifu_own_stall = perf.ifu_stall_ar_cycles + perf.ifu_stall_r_cycles + perf.ifu_stall_drop_cycles;

    printf("\n" C_SEC "▸ 2. 五级流水线活跃度与状态画像 (每行之和 = 100%%)" C_RESET "\n");
    printf("  ");
    print_lpad(C_LABEL, "流水级", 6);   printf(C_RULE " │ " C_RESET);
    print_rpad(C_LABEL, "有效推进", 8); printf(C_RULE " │ " C_RESET);
    print_rpad(C_LABEL, "自身停顿", 8); printf(C_RULE " │ " C_RESET);
    print_rpad(C_LABEL, "下游反压", 8); printf(C_RULE " │ " C_RESET);
    print_rpad(C_LABEL, "冲刷丢弃", 8); printf(C_RULE " │ " C_RESET);
    print_rpad(C_LABEL, "空闲气泡", 8); printf(C_RULE " │ " C_RESET);
    print_lpad(C_LABEL, "推进占比", 14); putchar('\n');

    printf("  ");
    print_repeat(C_RULE, "─", 6);  printf(C_RULE "─┼─" C_RESET);
    print_repeat(C_RULE, "─", 8);  printf(C_RULE "─┼─" C_RESET);
    print_repeat(C_RULE, "─", 8);  printf(C_RULE "─┼─" C_RESET);
    print_repeat(C_RULE, "─", 8);  printf(C_RULE "─┼─" C_RESET);
    print_repeat(C_RULE, "─", 8);  printf(C_RULE "─┼─" C_RESET);
    print_repeat(C_RULE, "─", 8);  printf(C_RULE "─┼─" C_RESET);
    print_repeat(C_RULE, "─", 14); putchar('\n');

    print_stage_row("IFU", perf.ifu_pass_cnt,  ifu_own_stall,           perf.ifu_stall_backend_cycles, perf.ifu_drop_cnt, 0,                  total_cyc);
    print_stage_row("IDU", perf.id_fire_cnt,   perf.id_stall_hazard_cyc, perf.id_stall_bp_cyc,          perf.id_flush_cnt, perf.id_bubble_cyc, total_cyc);
    print_stage_row("EXU", perf.ex_fire_cnt,   0,                        perf.ex_stall_bp_cyc,          perf.ex_flush_cnt, perf.ex_bubble_cyc, total_cyc);
    print_stage_row("LSU", perf.ls_fire_cnt,   perf.ls_busy_cyc,         0,                             0,                 perf.ls_bubble_cyc, total_cyc);
    print_stage_row("WBU", perf.wb_commit_cyc, 0,                        0,                             0,                 perf.wb_bubble_cyc, total_cyc);

    // ==================== 3. 数据冒险与控制冒险详析 ====================
    printf("\n" C_SEC "▸ 3. 数据冒险与控制冒险详析" C_RESET "\n");

    // 3.1 ID 数据冒险
    printf("  ");
    print_lpad(C_LABEL, "ID 冒险类型 (互斥主导归因)", 28);
    print_rpad(C_LABEL, "ID 停顿拍", 12);
    print_rpad(C_LABEL, "实致WB气泡", 12);
    print_rpad(C_LABEL, "占总周期", 10);
    printf("  ");
    print_lpad(C_LABEL, "气泡占比", 14); putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    const uint64_t haz_wb_bub[HAZ_NUM] = {
        perf.cpi_bubble[BUB_HAZ_RAW_EX_ALU],
        perf.cpi_bubble[BUB_HAZ_RAW_EX_LOAD],
        perf.cpi_bubble[BUB_HAZ_RAW_LS_ALU],
        perf.cpi_bubble[BUB_HAZ_RAW_LS_LOAD],
        perf.cpi_bubble[BUB_HAZ_RAW_WB],
        perf.cpi_bubble[BUB_HAZ_CSR]
    };

    for (int i = 0; i < HAZ_NUM; i++) {
        if (perf.haz_total_cyc[i] == 0 && haz_wb_bub[i] == 0) continue;
        double p = pct(haz_wb_bub[i], total_cyc);
        const char *col = (i == HAZ_RAW_EX_ALU || i == HAZ_RAW_LS_ALU || i == HAZ_RAW_WB) ? C_AMBER : C_RED;
        printf("  ");
        print_lpad(C_TEXT, kHazardNames[i], 28);
        print_rpad(C_MUTED, fmt_u64(perf.haz_total_cyc[i]), 12);
        print_rpad(C_BOLD,  fmt_u64(haz_wb_bub[i]),         12);
        printf("%s%9.2f%%%s  ", col, p, C_RESET);
        print_bar(col, p, haz_wb_bub[i], 14);
        putchar('\n');
    }
    if (perf.id_stall_hazard_cyc == 0) {
        printf("  " C_MUTED "(无数据/CSR 冒险停顿)" C_RESET "\n");
    } else {
        printf("  " C_LABEL "前递潜力    " C_TEXT "前递/旁路可消气泡 " C_GREEN "%s" C_MUTED " 拍 (%.2f%%)"
               C_RULE " │ " C_TEXT "Load-Use/LS-Load " C_RED "%s" C_MUTED " 拍 (%.2f%%)" C_RESET "\n",
               fmt_u64(bub_haz_fwd), pct(bub_haz_fwd, total_cyc),
               fmt_u64(bub_haz_lu),  pct(bub_haz_lu, total_cyc));
    }

    // 3.2 控制冒险 & Flush
    const uint64_t branch_tot = perf.branch_taken_cnt + perf.branch_not_taken_cnt;
    printf("\n  ");
    print_lpad(C_LABEL, "控制冒险 / Flush 原因", 28);
    print_rpad(C_LABEL, "冲刷次数", 12);
    print_rpad(C_LABEL, "占冲刷比", 10);
    printf("  ");
    print_lpad(C_LABEL, "说明", 26); putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    for (int i = 1; i < FLUSH_NUM; i++) {
        uint64_t cnt = perf.flush_cause_cnt[i];
        if (cnt == 0) continue;
        printf("  ");
        print_lpad(C_TEXT, kFlushNames[i], 28);
        print_rpad(C_BOLD, fmt_u64(cnt), 12);
        printf(C_AMBER "%9.2f%%" C_RESET "  ", pct(cnt, perf.flush_total_cnt));
        if (i == FLUSH_BRANCH) {
            printf(C_MUTED "Taken=%s / Total=%s (%.1f%%)" C_RESET,
                   fmt_u64(perf.branch_taken_cnt), fmt_u64(branch_tot),
                   pct(perf.branch_taken_cnt, branch_tot));
        } else if (i == FLUSH_JAL) {
            printf(C_MUTED "惩罚气泡 %s 拍" C_RESET, fmt_u64(perf.cpi_bubble[BUB_FLUSH_JAL]));
        } else if (i == FLUSH_JALR) {
            printf(C_MUTED "惩罚气泡 %s 拍" C_RESET, fmt_u64(perf.cpi_bubble[BUB_FLUSH_JALR]));
        }
        putchar('\n');
    }
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');
    printf("  " C_LABEL "冲刷损耗    "
           C_TEXT "废指令 " C_RED "%s" C_MUTED " 条 (IF:%s ID:%s EX:%s, 均 %.2f 条/次)"
           C_RULE " │ " C_TEXT "均罚 " C_AMBER "%.2f" C_MUTED " 拍/次" C_RESET "\n",
           fmt_u64(total_killed_insts),
           fmt_u64(perf.ifu_drop_cnt), fmt_u64(perf.id_flush_cnt), fmt_u64(perf.ex_flush_cnt),
           safe_div(total_killed_insts, perf.flush_total_cnt),
           safe_div(bub_fl_tot, perf.flush_total_cnt));

    // ==================== 4. 指令分类 ====================
    printf("\n" C_SEC "▸ 4. 已提交指令分类" C_RESET "\n");
    printf("  ");
    print_lpad(C_LABEL, "指令类别", 16);
    print_rpad(C_LABEL, "指令数",   14);
    print_rpad(C_LABEL, "指令占比", 10);
    putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    uint64_t sum_cat_inst = 0;
    for (int i = 0; i < CAT_NUM; i++) {
        uint64_t cnt = perf.inst_cnt[i];
        sum_cat_inst += cnt;
        if (cnt == 0) continue;

        double p = pct(cnt, total_inst);
        printf("  ");
        print_lpad(C_BOLD, kCatNames[i], 16);
        print_rpad(C_TEXT, fmt_u64(cnt), 14);
        printf(C_TEXT "%9.2f%%" C_RESET "  ", p);
        print_bar(C_ACCENT, p, cnt, 20);
        putchar('\n');
    }

    // ==================== 5. IFU 与 iCache 性能统计 ====================
    const uint64_t ifu_state_sum = perf.ifu_fetch_ok_cnt + perf.ifu_stall_ar_cycles +
                                   perf.ifu_stall_r_cycles + perf.ifu_stall_drop_cycles +
                                   perf.ifu_stall_backend_cycles;

    printf("\n" C_SEC "▸ 5. IFU 取指状态与 iCache 性能统计" C_RESET "\n");
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    print_cycle_row(C_GREEN, "IFU 有效送入 IDU (Pass)",        perf.ifu_pass_cnt,             total_cyc);
    print_cycle_row(C_RED,   "IFU 冲刷丢弃握手 (Drop)",        perf.ifu_drop_cnt,             total_cyc);
    print_cycle_row(C_AMBER, "IFU 等 AR / 两拍协议 (IDLE)",    perf.ifu_stall_ar_cycles,      total_cyc);
    print_cycle_row(pct(perf.ifu_stall_r_cycles, total_cyc) >= 25.0 ? C_RED : C_AMBER,
                             "IFU 正常等 iCache 返回 (!R)",    perf.ifu_stall_r_cycles,       total_cyc);
    if (perf.ifu_stall_drop_cycles > 0) {
        print_cycle_row(C_RED, "IFU 冲刷等丢弃响应 (Drop等R)", perf.ifu_stall_drop_cycles,    total_cyc);
    }
    print_cycle_row(pct(perf.ifu_stall_backend_cycles, total_cyc) >= 25.0 ? C_RED : C_STEEL,
                             "IFU 被 IDU 后端反压 (有R未收)",  perf.ifu_stall_backend_cycles, total_cyc);

    const uint64_t ic_cacheable_cnt = perf.icache_hit_cnt + perf.icache_miss_cnt;
    const uint64_t ic_total_cnt     = ic_cacheable_cnt + perf.icache_bypass_cnt;
    const double   ic_hit_rate      = pct(perf.icache_hit_cnt, ic_cacheable_cnt);
    const double   ic_miss_rate     = pct(perf.icache_miss_cnt, ic_cacheable_cnt);
    const double   ic_hit_time      = safe_div(perf.icache_hit_cycles, perf.icache_hit_cnt);
    const double   ic_miss_avg      = safe_div(perf.icache_miss_cycles, perf.icache_miss_cnt);
    const double   ic_miss_penalty  = (perf.icache_miss_cnt > 0 && perf.icache_hit_cnt > 0) ? (ic_miss_avg - ic_hit_time) : 0.0;
    const double   ic_amat          = safe_div(perf.icache_hit_cycles + perf.icache_miss_cycles, ic_cacheable_cnt);

    if (ic_total_cnt > 0) {
        const uint32_t line_bytes = (perf.icache_offset_w > 0) ? (1u << perf.icache_offset_w) : 0u;
        const uint32_t line_num   = (perf.icache_index_w >= 0) ? (1u << perf.icache_index_w) : 0u;
        const uint32_t total_bytes = line_bytes * line_num;

        char ic_hdr[128], hit_badge[48];
        if (total_bytes > 0) {
            snprintf(ic_hdr, sizeof(ic_hdr), "iCache (%uB = %uB×%u行, 纯净无反压延迟)", total_bytes, line_bytes, line_num);
        } else {
            snprintf(ic_hdr, sizeof(ic_hdr), "iCache (纯净无反压延迟)");
        }
        snprintf(hit_badge, sizeof(hit_badge), "命中率 %.2f%%", ic_hit_rate);
        const char *hr_col = (ic_hit_rate >= 80.0) ? C_GREEN : (ic_hit_rate >= 50.0) ? C_AMBER : C_RED;

        printf("\n  ");
        print_lpad(C_LABEL, ic_hdr, 56);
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
        if (perf.icache_bypass_cnt > 0) {
            print_ic_row(C_STEEL, "旁路 (Bypass)", perf.icache_bypass_cnt, ic_total_cnt, perf.icache_bypass_cycles);
        }

        printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');
        printf("  " C_LABEL "AMAT 汇总   " C_TEXT "HitTime " C_GREEN "%.2f"
               C_MUTED " · " C_TEXT "MissRate " C_AMBER "%.2f%%"
               C_MUTED " · " C_TEXT "MissPenalty " C_RED "%.2f"
               C_MUTED " · " C_TEXT "AMAT " C_TITLE "%.2f" C_MUTED " 拍" C_RESET "\n",
               ic_hit_time, ic_miss_rate, ic_miss_penalty, ic_amat);
        printf("  " C_LABEL "反压剥离    " C_TEXT "S_RESP 下游反压滞留 " C_STEEL "%s" C_MUTED " 拍 (占总周期 %.2f%%, 已从 AMAT 剥离)" C_RESET "\n",
               fmt_u64(perf.icache_resp_stall_cycles), pct(perf.icache_resp_stall_cycles, total_cyc));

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
                   C_TEXT "AvgPenalty=" C_RED "%.4f" C_MUTED "拍 (含Hit=%.4f)" C_RESET "\n",
                   fmt_u64(sd_hit_cnt), safe_div(sd_hit_cyc, sd_hit_cnt),
                   fmt_u64(sd_miss_cnt), fmt_u64(sd_tmt),
                   safe_div(sd_tmt, sd_miss_cnt),
                   safe_div(sd_miss_cyc, sd_miss_cnt));
        }
    }

    // ==================== 6. LSU 访存、地址分布与 AXI 仲裁 ====================
    const uint64_t load_bus_cyc  = perf.lsu_load_ar_cycles + perf.lsu_load_r_cycles;
    const uint64_t store_bus_cyc = perf.lsu_store_req_cycles + perf.lsu_store_b_cycles;
    const uint64_t load_tot_cyc  = perf.lsu_load_start_cycles + load_bus_cyc;
    const uint64_t store_tot_cyc = perf.lsu_store_start_cycles + store_bus_cyc;
    const uint64_t lsu_all_cnt   = perf.lsu_load_cnt + perf.lsu_store_cnt;
    const uint64_t lsu_all_bus   = load_bus_cyc + store_bus_cyc;
    const uint64_t lsu_all_tot   = load_tot_cyc + store_tot_cyc;

    printf("\n" C_SEC "▸ 6. LSU 访存延迟、地址空间分布与 AXI 仲裁竞争" C_RESET "\n");
    printf("  ");
    print_lpad(C_LABEL, "访存类型",       16);
    print_rpad(C_LABEL, "次数",           12);
    print_rpad(C_LABEL, "AR/REQ 均耗",    16);
    print_rpad(C_LABEL, "纯总线均耗",     16);
    print_rpad(C_LABEL, "含 IDLE 均耗",   18);
    putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    printf("  "); print_lpad(C_TEXT, "读操作 (Load)", 16);
    print_rpad(C_TEXT, fmt_u64(perf.lsu_load_cnt), 12);
    printf(C_MUTED "%13.2f 拍" C_BOLD "%13.2f" C_MUTED " 拍" C_BOLD "%15.2f" C_MUTED " 拍" C_RESET "\n",
           safe_div(perf.lsu_load_ar_cycles, perf.lsu_load_cnt),
           safe_div(load_bus_cyc, perf.lsu_load_cnt),
           safe_div(load_tot_cyc, perf.lsu_load_cnt));

    printf("  "); print_lpad(C_TEXT, "写操作 (Store)", 16);
    print_rpad(C_TEXT, fmt_u64(perf.lsu_store_cnt), 12);
    printf(C_MUTED "%13.2f 拍" C_BOLD "%13.2f" C_MUTED " 拍" C_BOLD "%15.2f" C_MUTED " 拍" C_RESET "\n",
           safe_div(perf.lsu_store_req_cycles, perf.lsu_store_cnt),
           safe_div(store_bus_cyc, perf.lsu_store_cnt),
           safe_div(store_tot_cyc, perf.lsu_store_cnt));

    printf("  "); print_lpad(C_TITLE, "访存合计 (All)", 16);
    print_rpad(C_BOLD, fmt_u64(lsu_all_cnt), 12);
    printf(C_MUTED "%13.2f 拍" C_TITLE "%13.2f" C_MUTED " 拍" C_TITLE "%15.2f" C_MUTED " 拍" C_RESET "\n",
           safe_div(perf.lsu_load_ar_cycles + perf.lsu_store_req_cycles, lsu_all_cnt),
           safe_div(lsu_all_bus, lsu_all_cnt),
           safe_div(lsu_all_tot, lsu_all_cnt));

    // 地址空间分布表
    printf("\n  ");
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

    // AXI 仲裁竞争
    if (perf.arb_cycles > 0) {
        printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');
        printf("  " C_LABEL "AXI 占用    "
               C_TEXT "空闲 " C_MUTED "%.1f%%"
               C_RULE " │ " C_TEXT "iCache(M0) " C_ACCENT "%.1f%%"
               C_RULE " │ " C_TEXT "LSU(M1) " C_AMBER "%.1f%%" C_RESET "\n",
               pct(perf.arb_idle_cycles, perf.arb_cycles),
               pct(perf.arb_m0_busy_cycles, perf.arb_cycles),
               pct(perf.arb_m1_busy_cycles, perf.arb_cycles));
        printf("  " C_LABEL "AXI 竞争    "
               C_TEXT "iCache 等 LSU " C_RED "%s" C_MUTED " 拍 (%.2f%%)"
               C_RULE " │ " C_TEXT "LSU 等 iCache " C_AMBER "%s" C_MUTED " 拍 (%.2f%%)"
               C_RULE " │ " C_TEXT "同拍抢占 " C_TEXT "%s" C_MUTED " 次" C_RESET "\n",
               fmt_u64(perf.arb_m0_wait_m1_cycles), pct(perf.arb_m0_wait_m1_cycles, perf.arb_cycles),
               fmt_u64(perf.arb_m1_wait_m0_cycles), pct(perf.arb_m1_wait_m0_cycles, perf.arb_cycles),
               fmt_u64(perf.arb_both_req_cycles));
    }

    // ==================== 7. 下一阶段优化收益上界估算 ====================
    if (total_cyc > 0 && total_inst > 0) {
        auto print_opt_row = [&](const char *label, uint64_t saved_cyc, const char *note) {
            double t_new = (double)(total_cyc - saved_cyc);
            double spd   = (t_new > 0.0) ? ((double)total_cyc / t_new) : 0.0;
            double cpi_n = (t_new > 0.0) ? (t_new / (double)total_inst) : 0.0;
            printf("  ");
            print_lpad(C_LABEL, label, 24);
            printf(C_TEXT "可省 " C_BOLD "%10s" C_MUTED " 拍  "
                   C_TEXT "加速 " C_GREEN "%.3fx" C_MUTED " (CPI=%.2f)  %s" C_RESET "\n",
                   fmt_u64(saved_cyc), spd, cpi_n, note);
        };

        printf("\n" C_SEC "▸ 7. 下一阶段优化收益上界估算 (基于 Top-Down 实测气泡)" C_RESET "\n");
        printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');
        print_opt_row("数据前递 + RF 旁路",   bub_haz_fwd, "消 EX/LS ALU 与 WB 冒险");
        print_opt_row("IFU 单拍取指 (去IDLE)", bub_fe_ar,   "突破 0.5 IPC 协议上限");
        print_opt_row("理想分支/跳转预测",     bub_fl_tot,  "消除全部 Flush 惩罚");
        print_opt_row("理想 dCache (0 阻塞)",  bub_lsu_tot, "消 Load/Store 总线停顿");
    }

    // ==================== 8. 计数器一致性自检 (7 项全链路) ====================
    const bool chk_cat   = (sum_cat_inst == total_inst);
    const bool chk_flow  =
        (perf.ifu_pass_cnt == perf.id_flush_cnt + perf.id_fire_cnt + (uint64_t)perf.last_id_valid) &&
        (perf.id_fire_cnt  == perf.ex_flush_cnt + perf.ex_fire_cnt + (uint64_t)perf.last_ex_valid) &&
        (perf.ex_fire_cnt  == perf.ls_fire_cnt  + (uint64_t)perf.last_ls_valid) &&
        (perf.ls_fire_cnt  == total_inst        + (uint64_t)perf.last_wb_valid);
    const bool chk_inst  = chk_cat && chk_flow;

    const bool chk_cpi   = (perf.cpi_commit == total_inst) && (cpi_sum_tot == total_cyc);

    const uint64_t id_sum = perf.id_fire_cnt + perf.id_stall_hazard_cyc + perf.id_stall_bp_cyc +
                            perf.id_flush_cnt + perf.id_bubble_cyc;
    const uint64_t ex_sum = perf.ex_fire_cnt + perf.ex_stall_bp_cyc + perf.ex_flush_cnt + perf.ex_bubble_cyc;
    const uint64_t ls_sum = perf.ls_fire_cnt + perf.ls_busy_cyc + perf.ls_bubble_cyc;
    const uint64_t wb_sum = perf.wb_commit_cyc + perf.wb_bubble_cyc;
    const bool chk_stage = (ifu_state_sum == total_cyc) && (id_sum == total_cyc) &&
                           (ex_sum == total_cyc) && (ls_sum == total_cyc) && (wb_sum == total_cyc);

    const bool chk_lsu   = (perf.inst_cnt[CAT_LOAD]  == perf.lsu_load_cnt) &&
                           (perf.inst_cnt[CAT_STORE] == perf.lsu_store_cnt);

    const bool chk_ic    = (ic_total_cnt == 0) || (ic_total_cnt == perf.ifu_fetch_ok_cnt);

    const uint64_t arb_sum = perf.arb_idle_cycles + perf.arb_m0_busy_cycles + perf.arb_m1_busy_cycles;
    const bool chk_arb   = (perf.arb_cycles == 0) || (arb_sum == perf.arb_cycles && perf.arb_cycles == total_cyc);

    const bool chk_clk   = (perf.ifu_cycles == total_cyc) && (perf.lsu_cycles == total_cyc) &&
                           (perf.arb_cycles == 0 || perf.arb_cycles == total_cyc);

    const int pass_cnt = (int)chk_inst + (int)chk_cpi + (int)chk_stage +
                         (int)chk_lsu + (int)chk_ic + (int)chk_arb + (int)chk_clk;

    char chk_badge[48];
    snprintf(chk_badge, sizeof(chk_badge), "%s %d/7", (pass_cnt == 7) ? "全部通过" : "存在异常", pass_cnt);

    putchar('\n');
    print_lpad(C_SEC, "▸ 8. 计数器一致性自检", 58);
    print_rpad((pass_cnt == 7) ? C_GREEN : C_RED, chk_badge, 22);
    putchar('\n');
    printf("  "); print_repeat(C_RULE, "─", 78); putchar('\n');

    auto print_chk = [](bool ok, const char *name) {
        printf("  %s%s%s ", ok ? C_GREEN : C_RED, ok ? "✓" : "✗", C_RESET);
        print_lpad(C_TEXT, name, 12);
    };

    print_chk(chk_inst, "指令流守恒");
    printf(C_MUTED "IF送=%s → ID冲=%s/出=%s → EX冲=%s/出=%s → LS出=%s → WB=%s" C_RESET "\n",
           fmt_u64(perf.ifu_pass_cnt), fmt_u64(perf.id_flush_cnt), fmt_u64(perf.id_fire_cnt),
           fmt_u64(perf.ex_flush_cnt), fmt_u64(perf.ex_fire_cnt),
           fmt_u64(perf.ls_fire_cnt),  fmt_u64(total_inst));

    print_chk(chk_cpi, "CPI 守恒");
    printf(C_MUTED "提交(%s) + 气泡(%s) = %s vs 总周期 %s" C_RESET "\n",
           fmt_u64(perf.cpi_commit), fmt_u64(cpi_sum_tot - perf.cpi_commit),
           fmt_u64(cpi_sum_tot), fmt_u64(total_cyc));

    print_chk(chk_stage, "五级周期和");
    printf(C_MUTED "IF=%s ID=%s EX=%s LS=%s WB=%s (目标 %s)" C_RESET "\n",
           fmt_u64(ifu_state_sum), fmt_u64(id_sum), fmt_u64(ex_sum),
           fmt_u64(ls_sum), fmt_u64(wb_sum), fmt_u64(total_cyc));

    print_chk(chk_lsu, "LSU 计数");
    printf(C_MUTED "提交(读=%s, 写=%s) vs LSU(读=%s, 写=%s)" C_RESET "\n",
           fmt_u64(perf.inst_cnt[CAT_LOAD]), fmt_u64(perf.inst_cnt[CAT_STORE]),
           fmt_u64(perf.lsu_load_cnt), fmt_u64(perf.lsu_store_cnt));

    print_chk(chk_ic, "iCache 计数");
    printf(C_MUTED "访问次数=%s vs IFU 握手=%s" C_RESET "\n",
           fmt_u64(ic_total_cnt), fmt_u64(perf.ifu_fetch_ok_cnt));

    print_chk(chk_arb, "AXI 仲裁和");
    printf(C_MUTED "空闲+M0+M1=%s vs 仲裁周期=%s" C_RESET "\n",
           fmt_u64(arb_sum), fmt_u64(perf.arb_cycles));

    print_chk(chk_clk, "时钟同步");
    printf(C_MUTED "Pipe=%s · IFU=%s · LSU=%s · Arb=%s" C_RESET "\n",
           fmt_u64(total_cyc), fmt_u64(perf.ifu_cycles),
           fmt_u64(perf.lsu_cycles), fmt_u64(perf.arb_cycles));

    print_repeat(C_ACCENT, "━", kReportWidth); putchar('\n');
}
