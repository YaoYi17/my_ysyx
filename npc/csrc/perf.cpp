#include "perf.h"
#include <stdio.h>
#include <string.h>
#include <inttypes.h>

struct PerfStat {
    uint64_t total_cycles;
    uint64_t inst_total, inst_alu, inst_load, inst_store, inst_br, inst_jmp, inst_sys;
    uint64_t icache_hit, icache_miss, icache_bypass, icache_miss_cyc;
    uint64_t ifu_fetch, ifu_drop;
    uint64_t lsu_load, lsu_store, lsu_load_cyc, lsu_store_cyc;
    uint64_t stall_load_use, stall_csr;
    uint64_t flush_br, flush_jmp, flush_sys;
    uint64_t arb_m0_cyc, arb_m1_cyc;
};
static struct PerfStat st;

struct BtraceHeader { char magic[4]; uint32_t version; uint64_t total_insts; };
struct BtraceRec    { uint32_t pc; uint32_t inst; uint32_t next_pc; };

static FILE *pc_fp = NULL, *br_fp = NULL;
static uint64_t br_insts = 0;
static bool ic_is_miss = false;

void perf_trace_open(const char *path) {
    if (path && *path) pc_fp = fopen(path, "wb");
}
void perf_trace_close(void) {
    if (pc_fp) { fclose(pc_fp); pc_fp = NULL; }
}
void perf_mtrace_open(const char *path) { (void)path; }
void perf_mtrace_close(void) {}

void perf_btrace_open(const char *path) {
    if (!path || !*path) return;
    br_fp = fopen(path, "wb");
    br_insts = 0;
    if (br_fp) {
        struct BtraceHeader hdr = { {'B','T','R','C'}, 1, 0 };
        fwrite(&hdr, sizeof(hdr), 1, br_fp);
    }
}
void perf_btrace_close(void) {
    if (!br_fp) return;
    struct BtraceHeader hdr = { {'B','T','R','C'}, 1, br_insts };
    fseek(br_fp, 0, SEEK_SET);
    fwrite(&hdr, sizeof(hdr), 1, br_fp);
    fclose(br_fp);
    br_fp = NULL;
}

void perf_reset(void) {
    ic_is_miss = false; 
    memset(&st, 0, sizeof(st)); 
}

void perf_on_commit(uint32_t pc, uint32_t inst, uint32_t next_pc) {
    st.inst_total++;
    uint32_t op = inst & 0x7f;

    switch (op) {
        case 0x33: case 0x13: case 0x37: case 0x17: st.inst_alu++;   break; 
        case 0x03:                                  st.inst_load++;  break; 
        case 0x23:                                  st.inst_store++; break; 
        case 0x63:                                  st.inst_br++;    break; 
        case 0x6f: case 0x67:                       st.inst_jmp++;   break; 
        case 0x73: case 0x0f:                       st.inst_sys++;   break; 
        default: break;
    }

    if (br_fp != NULL){
        br_insts++;
        if (op == 0x63 || op == 0x6f || op ==0x67){
            struct BtraceRec rec = {pc, inst, next_pc};
            fwrite(&rec, sizeof(rec), 1, br_fp);
        }
    }
}


void perf_on_icache_tick(int state, bool ar_fire, bool r_fire, bool cacheable,bool hit, uint32_t araddr, int offset_w, int index_w) {
    (void)r_fire; (void)offset_w; (void)index_w;
    
    if (ar_fire) {
        if(pc_fp != NULL) {
            fwrite(&araddr, sizeof(uint32_t), 1, pc_fp);
        }
        if (!cacheable) {
            st.icache_bypass++;
            ic_is_miss = false;
        } else if (hit) {
            st.icache_hit++;
            ic_is_miss = false;
        } else {
            st.icache_miss++;
            ic_is_miss = true;
        }
    }
    
    if ((state == 1 || state == 2) && ic_is_miss) {
        st.icache_miss_cyc++;
    }
}


void perf_on_ifu_tick(int state, bool ar_fire, bool r_fire, bool is_drop,
                      bool rvalid, uint32_t pc) {
    (void)state; (void)ar_fire; (void)rvalid; (void)pc;
    
    if (r_fire) {
        if (is_drop) st.ifu_drop++;
        else         st.ifu_fetch++;
    }
}

void perf_on_lsu_tick(int lsu_state, bool exec_valid, bool mem_re, bool mem_we,bool r_fire, bool b_fire, uint32_t addr) {
    (void)exec_valid; (void)mem_re; (void)mem_we; (void)addr;

    if (lsu_state == 1 || lsu_state == 2)      st.lsu_load_cyc++;
    else if (lsu_state == 3 || lsu_state == 4) st.lsu_store_cyc++;

    if (r_fire) st.lsu_load++;
    if (b_fire) st.lsu_store++;
}

void perf_on_arb_tick(int arb_state, bool m0_req, bool m1_req, bool choose_m1) {
    (void)m0_req; (void)m1_req; (void)choose_m1;

    if (arb_state == 1)      st.arb_m0_cyc++;
    else if (arb_state == 2) st.arb_m1_cyc++;
}


void perf_on_pipe_tick(
    bool if_to_id_valid, bool if_to_id_ready, bool ifu_in_idle, bool ifu_drop_resp, uint32_t ifu_inflight_pc,
    bool id_valid, bool id_hazard_stall, bool raw_ex, bool ex_is_load, bool raw_ls, bool ls_is_load,
    bool raw_wb, bool csr_hazard, bool id_to_ex_valid, bool id_to_ex_ready,
    bool ex_valid, bool ex_to_ls_ready,
    bool ls_valid, bool ls_to_wb_valid, bool ls_to_wb_ready, bool ls_is_store, bool ls_is_branch,
    bool ls_pc_src, bool ls_exc_taken,
    bool ls_flush, bool ex_flush, int flush_cause, bool wb_valid
) {
    (void)if_to_id_valid; (void)if_to_id_ready; (void)ifu_in_idle; (void)ifu_drop_resp; (void)ifu_inflight_pc;
    (void)ex_is_load; (void)ls_is_load; (void)raw_wb; (void)id_to_ex_valid; (void)id_to_ex_ready;
    (void)ex_valid; (void)ex_to_ls_ready; (void)ls_valid; (void)ls_to_wb_valid; (void)ls_to_wb_ready;
    (void)ls_is_store; (void)ls_is_branch; (void)ls_pc_src; (void)ls_exc_taken; (void)wb_valid;
    
    st.total_cycles++;
    bool any_flush = ls_flush || ex_flush;

    if (id_valid && id_hazard_stall && !any_flush) {
        if (csr_hazard)            st.stall_csr++;
        else if (raw_ex || raw_ls) st.stall_load_use++;
    }

    if (any_flush) {
        if (flush_cause == 3)                         st.flush_br++;
        else if (flush_cause == 4 || flush_cause == 5) st.flush_jmp++;
        else                                          st.flush_sys++;
    }
}


static double safe_pct(uint64_t a, uint64_t b) { return b ? 100.0 * (double)a / (double)b : 0.0; }
static double safe_avg(uint64_t a, uint64_t b) { return b ? (double)a / (double)b : 0.0; }

void perf_print(void) {
    if (st.total_cycles == 0) return;

    uint64_t ic_tot = st.icache_hit + st.icache_miss;
    printf("\n============== Perf Report ==============\n");
    printf("Cycles   : %" PRIu64 ", Insts: %" PRIu64 ", IPC: %.4f, CPI: %.4f\n",
           st.total_cycles, st.inst_total,
           safe_avg(st.inst_total, st.total_cycles),
           safe_avg(st.total_cycles, st.inst_total));

    printf("[Inst]   ALU: %" PRIu64 " (%.1f%%), Load: %" PRIu64 " (%.1f%%), Store: %" PRIu64 " (%.1f%%), "
           "Br: %" PRIu64 " (%.1f%%), Jmp: %" PRIu64 " (%.1f%%), Sys: %" PRIu64 " (%.1f%%)\n",
           st.inst_alu,   safe_pct(st.inst_alu,   st.inst_total),
           st.inst_load,  safe_pct(st.inst_load,  st.inst_total),
           st.inst_store, safe_pct(st.inst_store, st.inst_total),
           st.inst_br,    safe_pct(st.inst_br,    st.inst_total),
           st.inst_jmp,   safe_pct(st.inst_jmp,   st.inst_total),
           st.inst_sys,   safe_pct(st.inst_sys,   st.inst_total));

    printf("[ICache] hit: %" PRIu64 ", miss: %" PRIu64 ", bypass: %" PRIu64 ", hit_rate: %.2f%%, avg_miss: %.2f cyc\n",
           st.icache_hit, st.icache_miss, st.icache_bypass,
           safe_pct(st.icache_hit, ic_tot),
           safe_avg(st.icache_miss_cyc, st.icache_miss));

    printf("[IFU]    fetch: %" PRIu64 ", drop: %" PRIu64 "\n", st.ifu_fetch, st.ifu_drop);

    printf("[LSU]    load: %" PRIu64 " (avg %.2f cyc), store: %" PRIu64 " (avg %.2f cyc)\n",
           st.lsu_load,  safe_avg(st.lsu_load_cyc,  st.lsu_load),
           st.lsu_store, safe_avg(st.lsu_store_cyc, st.lsu_store));

    printf("[Pipe]   stall(load-use=%" PRIu64 ", csr=%" PRIu64 "), flush(br=%" PRIu64 ", jmp=%" PRIu64 ", sys=%" PRIu64 ")\n",
           st.stall_load_use, st.stall_csr, st.flush_br, st.flush_jmp, st.flush_sys);

    printf("[Arb]    M0(ICache): %" PRIu64 " (%.1f%%), M1(LSU): %" PRIu64 " (%.1f%%)\n",
           st.arb_m0_cyc, safe_pct(st.arb_m0_cyc, st.total_cycles),
           st.arb_m1_cyc, safe_pct(st.arb_m1_cyc, st.total_cycles));
    printf("=========================================\n");
}
