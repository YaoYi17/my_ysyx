// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Prototypes for DPI import and export functions.
//
// Verilator includes this file in all generated .cpp files that use DPI functions.
// Manually include this file where DPI .c import functions are declared to ensure
// the C functions match the expectations of the DPI imports.

#ifndef VERILATED_VNPC_SIM_TOP__DPI_H_
#define VERILATED_VNPC_SIM_TOP__DPI_H_  // guard

#include "svdpi.h"

#ifdef __cplusplus
extern "C" {
#endif


    // DPI IMPORTS
    // DPI import at /home/yao/ysyx-workbench/npc/vsrc/axi_bar.v:116:34
    extern void difftest_skip_mmio();
    // DPI import at /home/yao/ysyx-workbench/npc/vsrc/dpi.vh:15:30
    extern void dpi_sync_gpr(int idx, int val);
    // DPI import at /home/yao/ysyx-workbench/npc/vsrc/dpi.vh:7:30
    extern void dpi_sync_state(svBit commit_valid, int pc, int mstatus, int mtvec, int mepc, int mcause);
    // DPI import at /home/yao/ysyx-workbench/npc/sim/npc_sim_top.v:5:34
    extern int npc_pmem_read(int raddr);
    // DPI import at /home/yao/ysyx-workbench/npc/sim/npc_sim_top.v:6:34
    extern void npc_pmem_write(int waddr, int wdata, char wmask);
    // DPI import at /home/yao/ysyx-workbench/npc/vsrc/dpi.vh:17:30
    extern void perf_ifu_tick(int state, svBit ar_fire, svBit r_fire, svBit inst_done, int inst, int pc);
    // DPI import at /home/yao/ysyx-workbench/npc/vsrc/dpi.vh:26:30
    extern void perf_lsu_tick(int lsu_state, svBit exec_valid, svBit mem_re, svBit mem_we, svBit r_fire, svBit b_fire, int addr);
    // DPI import at /home/yao/ysyx-workbench/npc/vsrc/idu.v:43:38
    extern void set_npc_state(int state);
    // DPI import at /home/yao/ysyx-workbench/npc/vsrc/dpi.vh:6:30
    extern void trace_inst(int pc, int inst, int next_pc);
    // DPI import at /home/yao/ysyx-workbench/npc/vsrc/dpi.vh:5:30
    extern void trace_mem(svBit is_write, int addr, int data, int len);

#ifdef __cplusplus
}
#endif

#endif  // guard
