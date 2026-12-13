#include "perf.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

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
    "ALU", "LOAD", "STORE", "BRANCH", "JUMP", "CSR/SYS", "OTHER"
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
};

static PerfCounters perf = {};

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
                    perf.exu_done_cnt++; // 地址计算完成并移交 LSU
                    perf.lsu_load_start_cycles++;
                    perf.lsu_reg_load_cycles[reg]++;
                } else if (mem_we) {
                    perf.exu_done_cnt++; // 地址计算完成并移交 LSU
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
            }
            break;

        default:
            break;
    }
}

void perf_print(void) {
    const uint64_t total_cyc  = perf.total_cycles;
    const uint64_t total_inst = perf.commit_insts;

    printf("\n==================== Performance Counters ====================\n");
    printf("Total Cycles (DPI !rst) : %" PRIu64 "\n", total_cyc);
    printf("Committed Instructions  : %" PRIu64 "\n", total_inst);
    printf("IPC                     : %.6f\n", safe_div(total_inst, total_cyc));
    printf("CPI                     : %.6f\n", safe_div(total_cyc, total_inst));
    printf("Events: IFU_fetch=%" PRIu64 ", EXU_done=%" PRIu64
           ", LSU_load=%" PRIu64 ", LSU_store=%" PRIu64 "\n",
           perf.ifu_fetch_ok_cnt, perf.exu_done_cnt,
           perf.lsu_load_cnt, perf.lsu_store_cnt);

    // 1. 指令分类与平均周期
    printf("\n--- 1. Instruction Mix & Cycles per Category ---\n");
    printf("%-8s %10s %8s %10s %10s %10s %9s\n",
           "Category", "Count", "Inst%", "AvgTotal", "AvgFetch", "AvgExec", "Cycle%");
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
        printf("%-8s %10" PRIu64 " %7.2f%% %10.2f %10.2f %10.2f %8.2f%%\n",
               kCatNames[i], cnt, pct(cnt, total_inst),
               safe_div(c_sum, cnt), safe_div(f_cyc, cnt), safe_div(e_cyc, cnt),
               pct(c_sum, total_cyc));
    }

    // 2. IFU 停顿原因分解
    const uint64_t ifu_fetch_total = perf.ifu_fetch_ok_cnt + perf.ifu_stall_ar_cycles + perf.ifu_stall_r_cycles;
    const uint64_t ifu_backend_tot = perf.ifu_stall_backend_alu_cycles + perf.ifu_stall_backend_lsu_cycles;
    const uint64_t ifu_stall_tot   = total_cyc - perf.ifu_fetch_ok_cnt;
    printf("\n--- 2. IFU Status Breakdown (No-Fetch Rate: %.2f%%) ---\n", pct(ifu_stall_tot, total_cyc));
    printf("  IFU Fetch OK (R fire)      : %12" PRIu64 " (%6.2f%%)\n",
           perf.ifu_fetch_ok_cnt, pct(perf.ifu_fetch_ok_cnt, total_cyc));
    printf("  IFU Wait AR (IFU_IDLE)     : %12" PRIu64 " (%6.2f%%)\n",
           perf.ifu_stall_ar_cycles, pct(perf.ifu_stall_ar_cycles, total_cyc));
    printf("  IFU Wait R  (IFU_WAIT_R)   : %12" PRIu64 " (%6.2f%%)\n",
           perf.ifu_stall_r_cycles, pct(perf.ifu_stall_r_cycles, total_cyc));
    printf("  Backend Busy (ALU/Non-Mem) : %12" PRIu64 " (%6.2f%%)\n",
           perf.ifu_stall_backend_alu_cycles, pct(perf.ifu_stall_backend_alu_cycles, total_cyc));
    printf("  Backend Busy (LSU Load/St) : %12" PRIu64 " (%6.2f%%)\n",
           perf.ifu_stall_backend_lsu_cycles, pct(perf.ifu_stall_backend_lsu_cycles, total_cyc));
    printf("  [Summary] Fetch Phase=%.2f%% | Backend Phase=%.2f%%\n",
           pct(ifu_fetch_total, total_cyc), pct(ifu_backend_tot, total_cyc));

    // 3. LSU 访存延迟
    const uint64_t load_tot_cyc  = perf.lsu_load_start_cycles  + perf.lsu_load_bus_cycles;
    const uint64_t store_tot_cyc = perf.lsu_store_start_cycles + perf.lsu_store_bus_cycles;
    const uint64_t lsu_all_cnt   = perf.lsu_load_cnt + perf.lsu_store_cnt;
    const uint64_t lsu_all_bus   = perf.lsu_load_bus_cycles + perf.lsu_store_bus_cycles;
    const uint64_t lsu_all_tot   = load_tot_cyc + store_tot_cyc;
    printf("\n--- 3. LSU Latency ---\n");
    printf("  Load  : cnt=%10" PRIu64 " | avg_bus=%8.2f cyc | avg_total(incl.IDLE)=%8.2f cyc\n",
           perf.lsu_load_cnt,
           safe_div(perf.lsu_load_bus_cycles, perf.lsu_load_cnt),
           safe_div(load_tot_cyc, perf.lsu_load_cnt));
    printf("  Store : cnt=%10" PRIu64 " | avg_bus=%8.2f cyc | avg_total(incl.IDLE)=%8.2f cyc\n",
           perf.lsu_store_cnt,
           safe_div(perf.lsu_store_bus_cycles, perf.lsu_store_cnt),
           safe_div(store_tot_cyc, perf.lsu_store_cnt));
    printf("  All   : cnt=%10" PRIu64 " | avg_bus=%8.2f cyc | avg_total(incl.IDLE)=%8.2f cyc\n",
           lsu_all_cnt,
           safe_div(lsu_all_bus, lsu_all_cnt),
           safe_div(lsu_all_tot, lsu_all_cnt));

    // 4. 按地址空间拆解（便于后续评估 icache / dcache）
    printf("\n--- 4. Region Breakdown (IFU Fetch & LSU Access) ---\n");
    printf("%-6s | %10s %9s | %10s %9s | %10s %9s\n",
           "Region", "IFU_Cnt", "IFU_Avg", "Load_Cnt", "Load_Avg", "Store_Cnt", "Store_Avg");
    for (int r = 0; r < REG_NUM; r++) {
        if (perf.ifu_reg_cnt[r] == 0 &&
            perf.lsu_reg_load_cnt[r] == 0 &&
            perf.lsu_reg_store_cnt[r] == 0) {
            continue;
        }
        printf("%-6s | %10" PRIu64 " %9.2f | %10" PRIu64 " %9.2f | %10" PRIu64 " %9.2f\n",
               kRegionNames[r],
               perf.ifu_reg_cnt[r], safe_div(perf.ifu_reg_cycles[r], perf.ifu_reg_cnt[r]),
               perf.lsu_reg_load_cnt[r], safe_div(perf.lsu_reg_load_cycles[r], perf.lsu_reg_load_cnt[r]),
               perf.lsu_reg_store_cnt[r], safe_div(perf.lsu_reg_store_cycles[r], perf.lsu_reg_store_cnt[r]));
    }

    // 5. 一致性自检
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

    printf("\n--- 5. Consistency Self-Check ---\n");
    printf("  [%s] Inst count : sum_cat=%" PRIu64 ", commit=%" PRIu64 ", ifu_fetch=%" PRIu64 " (diff=%+" PRId64 " for ebreak)\n",
           chk_inst ? "PASS" : "WARN", sum_cat_inst, total_inst, perf.ifu_fetch_ok_cnt,
           (int64_t)perf.ifu_fetch_ok_cnt - (int64_t)total_inst);
    printf("  [%s] EXU count  : exu_done=%" PRIu64 " vs commit=%" PRIu64 "\n",
           chk_exu ? "PASS" : "WARN", perf.exu_done_cnt, total_inst);
    printf("  [%s] LSU count  : dec(L=%" PRIu64 ",S=%" PRIu64 ") vs lsu(L=%" PRIu64 ",S=%" PRIu64 ")\n",
           chk_lsu ? "PASS" : "WARN",
           perf.inst_cnt[CAT_LOAD], perf.inst_cnt[CAT_STORE],
           perf.lsu_load_cnt, perf.lsu_store_cnt);
    printf("  [%s] IFU cycles : sum_states=%" PRIu64 " vs total=%" PRIu64 "\n",
           chk_ifu ? "PASS" : "WARN", sum_ifu_cyc, total_cyc);
    printf("  [%s] Cat cycles : sum_cat=%" PRIu64 " + inflight=%" PRIu64 " vs total=%" PRIu64 "\n",
           chk_cyc ? "PASS" : "WARN", sum_cat_cyc, inflight_cyc, total_cyc);
    printf("  [%s] LSU cycles : dec_exec(L=%" PRIu64 ",S=%" PRIu64 ") vs lsu_tot(L=%" PRIu64 ",S=%" PRIu64 ")\n",
           chk_lsu_c ? "PASS" : "WARN",
           perf.inst_exec_cycles[CAT_LOAD], perf.inst_exec_cycles[CAT_STORE],
           load_tot_cyc, store_tot_cyc);
    printf("==============================================================\n");
}
