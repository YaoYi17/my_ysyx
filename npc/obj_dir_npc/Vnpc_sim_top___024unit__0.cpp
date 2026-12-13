// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vnpc_sim_top.h for the primary calling header

#include "Vnpc_sim_top__pch.h"

extern "C" void trace_mem(svBit is_write, int addr, int data, int len);

void Vnpc_sim_top___024unit____Vdpiimwrap_trace_mem_TOP____024unit(CData/*0:0*/ is_write, IData/*31:0*/ addr, IData/*31:0*/ data, IData/*31:0*/ len) {
    VL_DEBUG_IF(VL_DBG_MSGF("+        Vnpc_sim_top___024unit____Vdpiimwrap_trace_mem_TOP____024unit\n"); );
    // Body
    svBit is_write__Vcvt;
    is_write__Vcvt = is_write;
    int addr__Vcvt;
    addr__Vcvt = addr;
    int data__Vcvt;
    data__Vcvt = data;
    int len__Vcvt;
    len__Vcvt = len;
    trace_mem(is_write__Vcvt, addr__Vcvt, data__Vcvt, len__Vcvt);
}

extern "C" void trace_inst(int pc, int inst, int next_pc);

void Vnpc_sim_top___024unit____Vdpiimwrap_trace_inst_TOP____024unit(IData/*31:0*/ pc, IData/*31:0*/ inst, IData/*31:0*/ next_pc) {
    VL_DEBUG_IF(VL_DBG_MSGF("+        Vnpc_sim_top___024unit____Vdpiimwrap_trace_inst_TOP____024unit\n"); );
    // Body
    int pc__Vcvt;
    pc__Vcvt = pc;
    int inst__Vcvt;
    inst__Vcvt = inst;
    int next_pc__Vcvt;
    next_pc__Vcvt = next_pc;
    trace_inst(pc__Vcvt, inst__Vcvt, next_pc__Vcvt);
}

extern "C" void dpi_sync_state(svBit commit_valid, int pc, int mstatus, int mtvec, int mepc, int mcause);

void Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_state_TOP____024unit(CData/*0:0*/ commit_valid, IData/*31:0*/ pc, IData/*31:0*/ mstatus, IData/*31:0*/ mtvec, IData/*31:0*/ mepc, IData/*31:0*/ mcause) {
    VL_DEBUG_IF(VL_DBG_MSGF("+        Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_state_TOP____024unit\n"); );
    // Body
    svBit commit_valid__Vcvt;
    commit_valid__Vcvt = commit_valid;
    int pc__Vcvt;
    pc__Vcvt = pc;
    int mstatus__Vcvt;
    mstatus__Vcvt = mstatus;
    int mtvec__Vcvt;
    mtvec__Vcvt = mtvec;
    int mepc__Vcvt;
    mepc__Vcvt = mepc;
    int mcause__Vcvt;
    mcause__Vcvt = mcause;
    dpi_sync_state(commit_valid__Vcvt, pc__Vcvt, mstatus__Vcvt, mtvec__Vcvt, mepc__Vcvt, mcause__Vcvt);
}

extern "C" void dpi_sync_gpr(int idx, int val);

void Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_gpr_TOP____024unit(IData/*31:0*/ idx, IData/*31:0*/ val) {
    VL_DEBUG_IF(VL_DBG_MSGF("+        Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_gpr_TOP____024unit\n"); );
    // Body
    int idx__Vcvt;
    idx__Vcvt = idx;
    int val__Vcvt;
    val__Vcvt = val;
    dpi_sync_gpr(idx__Vcvt, val__Vcvt);
}

extern "C" void perf_ifu_tick(int state, svBit ar_fire, svBit r_fire, svBit inst_done, int inst, int pc);

void Vnpc_sim_top___024unit____Vdpiimwrap_perf_ifu_tick_TOP____024unit(IData/*31:0*/ state, CData/*0:0*/ ar_fire, CData/*0:0*/ r_fire, CData/*0:0*/ inst_done, IData/*31:0*/ inst, IData/*31:0*/ pc) {
    VL_DEBUG_IF(VL_DBG_MSGF("+        Vnpc_sim_top___024unit____Vdpiimwrap_perf_ifu_tick_TOP____024unit\n"); );
    // Body
    int state__Vcvt;
    state__Vcvt = state;
    svBit ar_fire__Vcvt;
    ar_fire__Vcvt = ar_fire;
    svBit r_fire__Vcvt;
    r_fire__Vcvt = r_fire;
    svBit inst_done__Vcvt;
    inst_done__Vcvt = inst_done;
    int inst__Vcvt;
    inst__Vcvt = inst;
    int pc__Vcvt;
    pc__Vcvt = pc;
    perf_ifu_tick(state__Vcvt, ar_fire__Vcvt, r_fire__Vcvt, inst_done__Vcvt, inst__Vcvt, pc__Vcvt);
}

extern "C" void perf_lsu_tick(int lsu_state, svBit exec_valid, svBit mem_re, svBit mem_we, svBit r_fire, svBit b_fire, int addr);

void Vnpc_sim_top___024unit____Vdpiimwrap_perf_lsu_tick_TOP____024unit(IData/*31:0*/ lsu_state, CData/*0:0*/ exec_valid, CData/*0:0*/ mem_re, CData/*0:0*/ mem_we, CData/*0:0*/ r_fire, CData/*0:0*/ b_fire, IData/*31:0*/ addr) {
    VL_DEBUG_IF(VL_DBG_MSGF("+        Vnpc_sim_top___024unit____Vdpiimwrap_perf_lsu_tick_TOP____024unit\n"); );
    // Body
    int lsu_state__Vcvt;
    lsu_state__Vcvt = lsu_state;
    svBit exec_valid__Vcvt;
    exec_valid__Vcvt = exec_valid;
    svBit mem_re__Vcvt;
    mem_re__Vcvt = mem_re;
    svBit mem_we__Vcvt;
    mem_we__Vcvt = mem_we;
    svBit r_fire__Vcvt;
    r_fire__Vcvt = r_fire;
    svBit b_fire__Vcvt;
    b_fire__Vcvt = b_fire;
    int addr__Vcvt;
    addr__Vcvt = addr;
    perf_lsu_tick(lsu_state__Vcvt, exec_valid__Vcvt, mem_re__Vcvt, mem_we__Vcvt, r_fire__Vcvt, b_fire__Vcvt, addr__Vcvt);
}
