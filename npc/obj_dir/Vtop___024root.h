// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vtop.h for the primary calling header

#ifndef VERILATED_VTOP___024ROOT_H_
#define VERILATED_VTOP___024ROOT_H_  // guard

#include "verilated.h"

class Vtop__Syms;
class Vtop___024unit;


class Vtop___024root final : public VerilatedModule {
  public:
    // CELLS
    Vtop___024unit* __PVT____024unit;

    // DESIGN SPECIFIC STATE
    VL_IN8(clk,0,0);
    VL_IN8(rst,0,0);
    VL_OUT8(pc_src_debug,0,0);
    CData/*3:0*/ top__DOT__alu_op;
    CData/*0:0*/ top__DOT__reg_write_en;
    CData/*0:0*/ top__DOT__pc_src;
    CData/*1:0*/ top__DOT__wb_src;
    CData/*0:0*/ top__DOT__mem_we;
    CData/*2:0*/ top__DOT__mem_type;
    CData/*0:0*/ top__DOT__mem_re;
    CData/*0:0*/ __Vtrigrprev__TOP__clk;
    CData/*0:0*/ __VactContinue;
    VL_OUT(pc,31,0);
    VL_OUT(rs1_data_debug,31,0);
    VL_OUT(a0_debug,31,0);
    IData/*31:0*/ top__DOT__pc_reg;
    IData/*31:0*/ top__DOT__rs2_data;
    IData/*31:0*/ top__DOT__imm;
    IData/*31:0*/ top__DOT__alu_in1;
    IData/*31:0*/ top__DOT__alu_in2;
    IData/*31:0*/ top__DOT__alu_res;
    IData/*31:0*/ top__DOT__mem_addr;
    IData/*31:0*/ top__DOT__mem_wdata;
    IData/*31:0*/ top__DOT__next_pc;
    IData/*31:0*/ top__DOT__inst;
    IData/*31:0*/ top__DOT__raw_rdata;
    IData/*31:0*/ top__DOT__wdata;
    IData/*31:0*/ __Vfunc_pmem_read__0__Vfuncout;
    IData/*31:0*/ __Vfunc_pmem_read__1__Vfuncout;
    IData/*31:0*/ __VstlIterCount;
    IData/*31:0*/ __VactIterCount;
    VlUnpacked<IData/*31:0*/, 32> top__DOT__my_rf__DOT__rf;
    VlUnpacked<CData/*0:0*/, 2> __Vm_traceActivity;
    VlTriggerVec<1> __VstlTriggered;
    VlTriggerVec<1> __VactTriggered;
    VlTriggerVec<1> __VnbaTriggered;

    // INTERNAL VARIABLES
    Vtop__Syms* const vlSymsp;

    // CONSTRUCTORS
    Vtop___024root(Vtop__Syms* symsp, const char* v__name);
    ~Vtop___024root();
    VL_UNCOPYABLE(Vtop___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
} VL_ATTR_ALIGNED(VL_CACHE_LINE_BYTES);


#endif  // guard
