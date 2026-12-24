#ifndef __PERF_H__
#define __PERF_H__

#include <stdbool.h>
#include <stdint.h>

void perf_reset(void);

void perf_on_commit(uint32_t pc, uint32_t inst, uint32_t next_pc);

void perf_on_ifu_tick(
    int state,
    bool ar_fire,
    bool r_fire,
    bool is_drop,
    bool rvalid,
    uint32_t pc
);

void perf_on_lsu_tick(
    int lsu_state,
    bool exec_valid,
    bool mem_re,
    bool mem_we,
    bool r_fire,
    bool b_fire,
    uint32_t addr
);

void perf_on_icache_tick(
    int state,
    bool ar_fire,
    bool r_fire,
    bool cacheable,
    bool hit,
    uint32_t araddr,
    int offset_w,
    int index_w
);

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
);

void perf_on_arb_tick(
    int arb_state,
    bool m0_req,
    bool m1_req,
    bool choose_m1
);

void perf_print(void);

void perf_trace_open(const char *path);
void perf_trace_close(void);
void perf_mtrace_open(const char *path);
void perf_mtrace_close(void);
void perf_btrace_open(const char *path);
void perf_btrace_close(void);

#endif