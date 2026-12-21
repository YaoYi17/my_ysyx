#ifndef __PERF_H__
#define __PERF_H__

#include <stdbool.h>
#include <stdint.h>

void perf_reset(void);

void perf_on_commit(uint32_t inst);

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
    uint32_t araddr
);

void perf_print(void);

void perf_trace_open(const char *path);
void perf_trace_close(void);
void perf_mtrace_open(const char *path);
void perf_mtrace_close(void);

#endif