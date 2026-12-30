#include "common.h"
#include "memory.h"
#ifdef NPC_SIM
#include "Vnpc_sim_top__Dpi.h"
#else
#include "VysyxSoCFull__Dpi.h"
#endif
#include "perf.h"

extern "C" {

// ==================== 1. 存储设备 DPI 接口 ====================
#ifdef NPC_SIM
int npc_pmem_read(int raddr) {
    uint32_t addr = (uint32_t)raddr & ~0x3u;
    if (addr == 0xa0000048u) return (int)(cycles_count & 0xffffffffu);
    if (addr == 0xa000004cu) return (int)(cycles_count >> 32);
    return (int)paddr_read(addr, 4);
}

void npc_pmem_write(int waddr, int wdata, char wmask) {
    uint32_t addr = (uint32_t)waddr;
    if ((addr & ~0x3u) == 0x10000000u) {
        putchar(wdata & 0xff);
        fflush(stdout);
        return;
    }
    uint32_t base = addr & ~0x3u;
    uint8_t  mask = (uint8_t)wmask;
    for (int i = 0; i < 4; i++) {
        if (mask & (1u << i)) {
            paddr_write(base + (uint32_t)i, 1, ((uint32_t)wdata >> (i * 8)) & 0xffu);
        }
    }
}
#else
void mrom_read(int raddr, int *rdata) {
    *rdata = (int)paddr_read((paddr_t)raddr & ~0x3u, 4);
}

void flash_read(int addr, int *data) {
    uint32_t offset = (uint32_t)addr & ~0x3u;
    if (offset + 4 <= FLASH_SIZE) {
        *data = (int)paddr_read(FLASH_BASE + offset, 4);
    } else {
        fprintf(stderr, "[FLASH] flash_read offset 0x%08x out of bounds\n", (uint32_t)addr);
        *data = 0;
    }
}

int psram_read(int addr) {
    uint32_t offset = (uint32_t)addr & (PSRAM_SIZE - 1);
    return (int)paddr_read(PSRAM_BASE + offset, 1);
}

void psram_write(int addr, char data) {
    uint32_t offset = (uint32_t)addr & (PSRAM_SIZE - 1);
    paddr_write(PSRAM_BASE + offset, 1, (uint8_t)data);
}

int sdram_read(int addr) {
    uint32_t offset = (uint32_t)addr & (SDRAM_SIZE - 1);
    return (int)paddr_read(SDRAM_BASE + offset, 2);
}

void sdram_write(int addr, int data, char dqm) {
    uint32_t offset = (uint32_t)addr & (SDRAM_SIZE - 1);
    uint8_t  mask   = (uint8_t)dqm;
    if (!(mask & 0x1)) paddr_write(SDRAM_BASE + offset,     1, (uint32_t)data & 0xff);
    if (!(mask & 0x2)) paddr_write(SDRAM_BASE + offset + 1, 1, ((uint32_t)data >> 8) & 0xff);
}
#endif
// ==================== 2. CPU 状态同步与控制 ====================

void dpi_sync_state(svBit commit_valid, int commit_pc, int pc, int mstatus, int mtvec, int mepc, int mcause) {
    sim_cpu.commit_valid = (commit_valid != 0);
    sim_cpu.commit_pc    = (uint32_t)commit_pc;
    sim_cpu.pc           = (uint32_t)pc;
    sim_cpu.csr_mstatus  = (uint32_t)mstatus;
    sim_cpu.csr_mtvec    = (uint32_t)mtvec;
    sim_cpu.csr_mepc     = (uint32_t)mepc;
    sim_cpu.csr_mcause   = (uint32_t)mcause;
}

void dpi_sync_gpr(int idx, int val) {
    if (idx == 0) {
        sim_cpu.gpr[0] = 0;
    } else if (idx > 0 && idx < 16) {
        sim_cpu.gpr[idx] = (uint32_t)val;
    }
}

void set_npc_state(int state) {
    (void)state;
    is_ebreak_hit = true;
}

// ==================== 3. Trace 与 DiffTest 钩子 ====================

void trace_inst(int pc, int inst, int next_pc) {
    itrace_record((uint32_t)pc, (uint32_t)inst, (uint32_t)next_pc);
}

void perf_commit_inst(int pc, int inst, int next_pc) {
    perf_on_commit((uint32_t)pc, (uint32_t)inst, (uint32_t)next_pc);
}

void trace_mem(svBit is_write, int addr, int data, int len) {
    mtrace_record(is_write != 0, (uint32_t)addr, (uint32_t)data, len);
}

void difftest_skip_mmio() {
    difftest_skip_ref();
}


// ==================== 4. 性能计数器 ====================
void perf_ifu_tick(int state, svBit ar_fire, svBit r_fire, svBit is_drop, svBit rvalid, int pc) {
    perf_on_ifu_tick(state, ar_fire != 0, r_fire != 0, is_drop != 0, rvalid != 0, (uint32_t)pc);
}

void perf_lsu_tick(int lsu_state, svBit exec_valid, svBit mem_re, svBit mem_we, svBit r_fire, svBit b_fire, int addr) {
    perf_on_lsu_tick(lsu_state, exec_valid != 0, mem_re != 0, mem_we != 0, r_fire != 0, b_fire != 0, (uint32_t)addr);
}

void perf_icache_tick(int state, svBit ar_fire, svBit r_fire, svBit cacheable, svBit hit, int araddr, int offset_w, int index_w) {
    perf_on_icache_tick(state, ar_fire != 0, r_fire != 0, cacheable != 0, hit != 0, (uint32_t)araddr, offset_w, index_w);
}

void perf_pipe_tick(
    svBit if_to_id_valid,
    svBit if_to_id_ready,
    svBit ifu_in_idle,
    svBit ifu_drop_resp,
    int ifu_inflight_pc,

    svBit id_valid,
    svBit id_hazard_stall,
    svBit raw_ex,
    svBit ex_is_load,
    svBit raw_ls,
    svBit ls_is_load,
    svBit raw_wb,
    svBit csr_hazard,
    svBit id_to_ex_valid,
    svBit id_to_ex_ready,

    svBit ex_valid,
    svBit ex_to_ls_ready,

    svBit ls_valid,
    svBit ls_to_wb_valid,
    svBit ls_to_wb_ready,
    svBit ls_is_store,
    svBit ls_is_branch,
    svBit ls_pc_src,
    svBit ls_exc_taken,

    svBit ls_flush,
    svBit ex_flush,
    int flush_cause,

    svBit wb_valid
) {
    perf_on_pipe_tick(
        if_to_id_valid != 0,
        if_to_id_ready != 0,
        ifu_in_idle != 0,
        ifu_drop_resp != 0,
        (uint32_t)ifu_inflight_pc,

        id_valid != 0,
        id_hazard_stall != 0,
        raw_ex != 0,
        ex_is_load != 0,
        raw_ls != 0,
        ls_is_load != 0,
        raw_wb != 0,
        csr_hazard != 0,
        id_to_ex_valid != 0,
        id_to_ex_ready != 0,

        ex_valid != 0,
        ex_to_ls_ready != 0,

        ls_valid != 0,
        ls_to_wb_valid != 0,
        ls_to_wb_ready != 0,
        ls_is_store != 0,
        ls_is_branch != 0,
        ls_pc_src != 0,
        ls_exc_taken != 0,

        ls_flush != 0,
        ex_flush != 0,
        flush_cause,

        wb_valid != 0
    );
}

void perf_arb_tick(int arb_state, svBit m0_req, svBit m1_req, svBit choose_m1) {
    perf_on_arb_tick(arb_state, m0_req != 0, m1_req != 0, choose_m1 != 0);
}
}
