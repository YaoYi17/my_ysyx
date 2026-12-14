// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vnpc_sim_top__Syms.h"


void Vnpc_sim_top___024root__trace_chg_0_sub_0(Vnpc_sim_top___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vnpc_sim_top___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root__trace_chg_0\n"); );
    // Body
    Vnpc_sim_top___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vnpc_sim_top___024root*>(voidSelf);
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vnpc_sim_top___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vnpc_sim_top___024root__trace_chg_dtype____0(Vnpc_sim_top___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 16>& __VdtypeVar);
void Vnpc_sim_top___024root__trace_chg_dtype____1(Vnpc_sim_top___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 16>& __VdtypeVar);
void Vnpc_sim_top___024root__trace_chg_dtype____2(Vnpc_sim_top___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*25:0*/, 16>& __VdtypeVar);

void Vnpc_sim_top___024root__trace_chg_0_sub_0(Vnpc_sim_top___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root__trace_chg_0_sub_0\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[0U]))) {
        bufp->chgBit(oldp+0,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__load_fault));
    }
    if (VL_UNLIKELY(((vlSelfRef.__Vm_traceActivity[1U] 
                      | vlSelfRef.__Vm_traceActivity[2U])))) {
        bufp->chgBit(oldp+1,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready));
        bufp->chgBit(oldp+2,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid));
        bufp->chgBit(oldp+3,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready));
        bufp->chgBit(oldp+4,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid));
        bufp->chgBit(oldp+5,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready) 
                              & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_wr))));
        bufp->chgBit(oldp+6,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_bvalid));
        bufp->chgBit(oldp+7,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_arready));
        bufp->chgBit(oldp+8,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid) 
                              & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd))));
        bufp->chgBit(oldp+9,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready) 
                              & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd))));
        bufp->chgBit(oldp+10,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_rvalid));
        bufp->chgIData(oldp+11,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr),32);
        bufp->chgIData(oldp+12,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata),32);
        bufp->chgIData(oldp+13,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr),32);
        bufp->chgCData(oldp+14,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb),4);
        bufp->chgCData(oldp+15,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)
                                  ? (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arsize)
                                  : 0U)),3);
        bufp->chgCData(oldp+16,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd)
                                  ? (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arsize)
                                  : 2U)),3);
        bufp->chgBit(oldp+17,(((IData)(vlSelfRef.npc_sim_top__DOT__aw_seen) 
                               | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready) 
                                  & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid)))));
        bufp->chgBit(oldp+18,(((IData)(vlSelfRef.npc_sim_top__DOT__w_seen) 
                               | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready) 
                                  & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid)))));
        bufp->chgIData(oldp+19,(((IData)(vlSelfRef.npc_sim_top__DOT__aw_seen)
                                  ? vlSelfRef.npc_sim_top__DOT__aw_addr_q
                                  : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr)),32);
        bufp->chgIData(oldp+20,(((IData)(vlSelfRef.npc_sim_top__DOT__w_seen)
                                  ? vlSelfRef.npc_sim_top__DOT__w_data_q
                                  : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata)),32);
        bufp->chgCData(oldp+21,(((IData)(vlSelfRef.npc_sim_top__DOT__w_seen)
                                  ? (IData)(vlSelfRef.npc_sim_top__DOT__w_strb_q)
                                  : (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb))),4);
        bufp->chgBit(oldp+22,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done));
        bufp->chgBit(oldp+23,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid));
        bufp->chgBit(oldp+24,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arvalid));
        bufp->chgBit(oldp+25,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arready));
        bufp->chgBit(oldp+26,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid));
        bufp->chgBit(oldp+27,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready));
        bufp->chgBit(oldp+28,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr))));
        bufp->chgBit(oldp+29,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr))));
        bufp->chgBit(oldp+30,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr))));
        bufp->chgBit(oldp+31,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid));
        bufp->chgBit(oldp+32,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd))));
        bufp->chgBit(oldp+33,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd))));
        bufp->chgBit(oldp+34,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_rready));
        bufp->chgBit(oldp+35,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid));
        bufp->chgBit(oldp+36,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd))));
        bufp->chgBit(oldp+37,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd))));
        bufp->chgBit(oldp+38,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_rready));
        bufp->chgBit(oldp+39,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid));
        bufp->chgBit(oldp+40,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr))));
        bufp->chgBit(oldp+41,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid));
        bufp->chgBit(oldp+42,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr))));
        bufp->chgBit(oldp+43,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr))));
        bufp->chgBit(oldp+44,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_bready));
        bufp->chgBit(oldp+45,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid));
        bufp->chgBit(oldp+46,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready));
        bufp->chgBit(oldp+47,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid));
        bufp->chgBit(oldp+48,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready));
        bufp->chgBit(oldp+49,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid));
        bufp->chgBit(oldp+50,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready));
        bufp->chgBit(oldp+51,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid));
        bufp->chgBit(oldp+52,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready));
        bufp->chgBit(oldp+53,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid));
        bufp->chgBit(oldp+54,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready));
        bufp->chgBit(oldp+55,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd))));
        bufp->chgBit(oldp+56,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd))));
        bufp->chgBit(oldp+57,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr))));
        bufp->chgBit(oldp+58,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__awready));
        bufp->chgBit(oldp+59,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr))));
        bufp->chgBit(oldp+60,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__wready));
        bufp->chgBit(oldp+61,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready) 
                               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr))));
        bufp->chgBit(oldp+62,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req));
        bufp->chgBit(oldp+63,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid) 
                               | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req))));
        bufp->chgBit(oldp+64,(((~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant) 
                                   & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid))) 
                               & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid) 
                                  | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req)))));
        bufp->chgBit(oldp+65,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__r_done));
        bufp->chgBit(oldp+66,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__b_done));
        bufp->chgBit(oldp+67,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd));
        bufp->chgBit(oldp+68,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr));
        bufp->chgBit(oldp+69,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd));
        bufp->chgBit(oldp+70,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr));
        bufp->chgBit(oldp+71,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__awready) 
                               & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid) 
                                  & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr)))));
        bufp->chgBit(oldp+72,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__wready) 
                               & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid) 
                                  & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr)))));
        bufp->chgBit(oldp+73,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_fire));
        bufp->chgBit(oldp+74,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_fire));
        bufp->chgBit(oldp+75,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire));
        bufp->chgBit(oldp+76,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire));
        bufp->chgBit(oldp+77,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid) 
                               & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready) 
                                  & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd)))));
        bufp->chgIData(oldp+78,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr),32);
        bufp->chgBit(oldp+79,((0x02000000U == (0xffff0000U 
                                               & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr))));
        bufp->chgBit(oldp+80,(((0x02000000U == (0xffff0000U 
                                                & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr)) 
                               | ((0x80000000U > vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr) 
                                  | (0x88000000U <= vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr)))));
        bufp->chgBit(oldp+81,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd));
        bufp->chgBit(oldp+82,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd));
        bufp->chgBit(oldp+83,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_wr));
        bufp->chgBit(oldp+84,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr));
    }
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[2U]))) {
        bufp->chgBit(oldp+85,(((IData)(vlSelfRef.npc_sim_top__DOT__r_beat_q) 
                               == (IData)(vlSelfRef.npc_sim_top__DOT__r_len_q))));
        bufp->chgIData(oldp+86,(vlSelfRef.npc_sim_top__DOT__r_data_q),32);
        bufp->chgCData(oldp+87,(vlSelfRef.npc_sim_top__DOT__aw_id_q),4);
        bufp->chgCData(oldp+88,(vlSelfRef.npc_sim_top__DOT__r_id_q),4);
        bufp->chgBit(oldp+89,(vlSelfRef.npc_sim_top__DOT__r_busy));
        bufp->chgIData(oldp+90,(vlSelfRef.npc_sim_top__DOT__r_next_addr),32);
        bufp->chgCData(oldp+91,(vlSelfRef.npc_sim_top__DOT__r_len_q),8);
        bufp->chgCData(oldp+92,(vlSelfRef.npc_sim_top__DOT__r_beat_q),8);
        bufp->chgBit(oldp+93,(vlSelfRef.npc_sim_top__DOT__w_resp_busy));
        bufp->chgBit(oldp+94,(vlSelfRef.npc_sim_top__DOT__aw_seen));
        bufp->chgBit(oldp+95,(vlSelfRef.npc_sim_top__DOT__w_seen));
        bufp->chgIData(oldp+96,(vlSelfRef.npc_sim_top__DOT__aw_addr_q),32);
        bufp->chgIData(oldp+97,(vlSelfRef.npc_sim_top__DOT__w_data_q),32);
        bufp->chgCData(oldp+98,(vlSelfRef.npc_sim_top__DOT__w_strb_q),4);
        bufp->chgCData(oldp+99,(((IData)(vlSelfRef.npc_sim_top__DOT__aw_seen)
                                  ? (IData)(vlSelfRef.npc_sim_top__DOT__aw_id_q)
                                  : 0U)),4);
        bufp->chgBit(oldp+100,((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state))));
        bufp->chgIData(oldp+101,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg),32);
        bufp->chgIData(oldp+102,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst),32);
        bufp->chgIData(oldp+103,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__next_pc),32);
        Vnpc_sim_top___024root__trace_chg_dtype____0(vlSelf, bufp, 104, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf);
        bufp->chgCData(oldp+120,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arsize),3);
        bufp->chgCData(oldp+121,((0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                 >> 0x0000000fU))),4);
        bufp->chgCData(oldp+122,((0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                 >> 0x00000014U))),4);
        bufp->chgCData(oldp+123,((0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                 >> 7U))),4);
        bufp->chgIData(oldp+124,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data),32);
        bufp->chgIData(oldp+125,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data),32);
        bufp->chgIData(oldp+126,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1),32);
        bufp->chgIData(oldp+127,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2),32);
        bufp->chgIData(oldp+128,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr),32);
        bufp->chgCData(oldp+129,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op),4);
        bufp->chgBit(oldp+130,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en));
        bufp->chgBit(oldp+131,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src));
        bufp->chgCData(oldp+132,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src),2);
        bufp->chgSData(oldp+133,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr),12);
        bufp->chgBit(oldp+134,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_write_en));
        bufp->chgBit(oldp+135,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ecall_taken));
        bufp->chgBit(oldp+136,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mret_taken));
        bufp->chgCData(oldp+137,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_funct3),3);
        bufp->chgBit(oldp+138,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ifu_fault));
        bufp->chgBit(oldp+139,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken));
        bufp->chgIData(oldp+140,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ifu_fault)
                                   ? 1U : ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ecall_taken)
                                            ? 0x0000000bU
                                            : ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__load_fault)
                                                ? 5U
                                                : 7U)))),32);
        bufp->chgBit(oldp+141,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we));
        bufp->chgCData(oldp+142,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type),3);
        bufp->chgBit(oldp+143,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_re));
        bufp->chgIData(oldp+144,(((IData)(4U) + vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg)),32);
        bufp->chgIData(oldp+145,((0xfffffffeU & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)),32);
        bufp->chgIData(oldp+146,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_data_q),32);
        bufp->chgCData(oldp+147,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q),2);
        bufp->chgIData(oldp+148,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q),32);
        bufp->chgIData(oldp+149,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata),32);
        bufp->chgIData(oldp+150,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wdata),32);
        bufp->chgCData(oldp+151,((0x0000000fU & ((- (IData)((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we))) 
                                                 & (((1U 
                                                      == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))
                                                      ? 
                                                     ((2U 
                                                       & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)
                                                       ? 0x0cU
                                                       : 3U)
                                                      : 
                                                     (((IData)(1U) 
                                                       << 
                                                       (3U 
                                                        & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)) 
                                                      & (- (IData)(
                                                                   (2U 
                                                                    == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type)))))) 
                                                    | (- (IData)(
                                                                 (0U 
                                                                  == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type)))))))),4);
        bufp->chgIData(oldp+152,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__clint_rdata),32);
        bufp->chgBit(oldp+153,(((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_funct3)) 
                                & (3U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src)))));
        bufp->chgIData(oldp+154,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2),32);
        bufp->chgIData(oldp+155,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata),32);
        bufp->chgIData(oldp+156,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__csr_rdata),32);
        bufp->chgIData(oldp+157,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mtvec),32);
        bufp->chgIData(oldp+158,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mepc),32);
        bufp->chgIData(oldp+159,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mcause),32);
        bufp->chgIData(oldp+160,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus),32);
        bufp->chgIData(oldp+161,(((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))
                                   ? ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))
                                       ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__csr_rdata
                                       : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata)
                                   : ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))
                                       ? ((IData)(4U) 
                                          + vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg)
                                       : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr))),32);
        bufp->chgBit(oldp+162,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__commit_valid_reg));
        bufp->chgCData(oldp+163,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state),2);
        bufp->chgBit(oldp+164,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write));
        bufp->chgBit(oldp+165,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant));
        bufp->chgBit(oldp+166,((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant)))));
        bufp->chgQData(oldp+167,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime),64);
        bufp->chgBit(oldp+169,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending));
        bufp->chgBit(oldp+170,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__aw_got));
        bufp->chgBit(oldp+171,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__w_got));
        bufp->chgBit(oldp+172,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending));
        bufp->chgQData(oldp+173,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle),64);
        bufp->chgCData(oldp+175,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state),2);
        bufp->chgBit(oldp+176,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q));
        Vnpc_sim_top___024root__trace_chg_dtype____1(vlSelf, bufp, 177, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr);
        Vnpc_sim_top___024root__trace_chg_dtype____2(vlSelf, bufp, 193, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr);
        bufp->chgSData(oldp+209,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__valid_arr),16);
        bufp->chgCData(oldp+210,((0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                                 >> 2U))),4);
        bufp->chgIData(oldp+211,((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                  >> 6U)),26);
        bufp->chgCData(oldp+212,((0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q 
                                                 >> 2U))),4);
        bufp->chgIData(oldp+213,((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q 
                                  >> 6U)),26);
        bufp->chgCData(oldp+214,((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                  >> 0x0000001cU)),4);
        bufp->chgBit(oldp+215,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_cacheable));
        bufp->chgBit(oldp+216,(((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_cacheable) 
                                & (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__valid_arr) 
                                    >> (0x0000000fU 
                                        & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                           >> 2U))) 
                                   & ((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                       >> 6U) == vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr
                                      [(0x0000000fU 
                                        & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                           >> 2U))])))));
        bufp->chgCData(oldp+217,((0x0000007fU & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)),7);
        bufp->chgCData(oldp+218,((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                  >> 0x00000019U)),7);
        bufp->chgCData(oldp+219,((7U & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                        >> 0x0000000cU))),3);
        bufp->chgCData(oldp+220,((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                  >> 0x0000001aU)),6);
        bufp->chgIData(oldp+221,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm),32);
        bufp->chgIData(oldp+222,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__i_imm),32);
        bufp->chgIData(oldp+223,((((- (IData)((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                               >> 0x0000001fU))) 
                                   << 0x0000000cU) 
                                  | ((0x00000fe0U & 
                                      (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                       >> 0x00000014U)) 
                                     | (0x0000001fU 
                                        & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                           >> 7U))))),32);
        bufp->chgIData(oldp+224,((((- (IData)((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                               >> 0x0000001fU))) 
                                   << 0x0000000dU) 
                                  | ((((2U & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                              >> 0x0000001eU)) 
                                       | (1U & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                >> 7U))) 
                                      << 0x0000000bU) 
                                     | ((0x000007e0U 
                                         & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                            >> 0x00000014U)) 
                                        | (0x0000001eU 
                                           & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                              >> 7U)))))),32);
        bufp->chgIData(oldp+225,((0xfffff000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)),32);
        bufp->chgIData(oldp+226,(((((0x00000ffeU & 
                                     ((- (IData)((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                  >> 0x0000001fU))) 
                                      << 1U)) | (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                 >> 0x0000001fU)) 
                                   << 0x00000014U) 
                                  | ((((0x000001feU 
                                        & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                           >> 0x0000000bU)) 
                                       | (1U & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                >> 0x00000014U))) 
                                      << 0x0000000bU) 
                                     | (0x000007feU 
                                        & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                           >> 0x00000014U))))),32);
        bufp->chgCData(oldp+227,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state),2);
        bufp->chgIData(oldp+228,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg),32);
        bufp->chgCData(oldp+229,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state),3);
        bufp->chgBit(oldp+230,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done));
        bufp->chgBit(oldp+231,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done));
        bufp->chgSData(oldp+232,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data),16);
        bufp->chgCData(oldp+233,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__byte_data),8);
        bufp->chgBit(oldp+234,(((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken)) 
                                & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en))));
        bufp->chgIData(oldp+235,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__i),32);
        bufp->chgBit(oldp+236,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state));
        bufp->chgBit(oldp+237,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q));
        bufp->chgBit(oldp+238,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write));
    }
    bufp->chgBit(oldp+239,(vlSelfRef.clock));
    bufp->chgBit(oldp+240,(vlSelfRef.reset));
    bufp->chgBit(oldp+241,((1U & (~ ((IData)(vlSelfRef.reset) 
                                     | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending))))));
    bufp->chgBit(oldp+242,(((~ (IData)(vlSelfRef.reset)) 
                            & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending))));
    bufp->chgBit(oldp+243,(((~ (IData)(vlSelfRef.reset)) 
                            & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending))));
    bufp->chgIData(oldp+244,(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i),32);
}

void Vnpc_sim_top___024root__trace_chg_dtype____0(Vnpc_sim_top___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 16>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root__trace_chg_dtype____0\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgIData(oldp+0,(__VdtypeVar[15]),32);
    bufp->chgIData(oldp+1,(__VdtypeVar[14]),32);
    bufp->chgIData(oldp+2,(__VdtypeVar[13]),32);
    bufp->chgIData(oldp+3,(__VdtypeVar[12]),32);
    bufp->chgIData(oldp+4,(__VdtypeVar[11]),32);
    bufp->chgIData(oldp+5,(__VdtypeVar[10]),32);
    bufp->chgIData(oldp+6,(__VdtypeVar[9]),32);
    bufp->chgIData(oldp+7,(__VdtypeVar[8]),32);
    bufp->chgIData(oldp+8,(__VdtypeVar[7]),32);
    bufp->chgIData(oldp+9,(__VdtypeVar[6]),32);
    bufp->chgIData(oldp+10,(__VdtypeVar[5]),32);
    bufp->chgIData(oldp+11,(__VdtypeVar[4]),32);
    bufp->chgIData(oldp+12,(__VdtypeVar[3]),32);
    bufp->chgIData(oldp+13,(__VdtypeVar[2]),32);
    bufp->chgIData(oldp+14,(__VdtypeVar[1]),32);
    bufp->chgIData(oldp+15,(__VdtypeVar[0]),32);
}

void Vnpc_sim_top___024root__trace_chg_dtype____1(Vnpc_sim_top___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*31:0*/, 16>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root__trace_chg_dtype____1\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgIData(oldp+0,(__VdtypeVar[15]),32);
    bufp->chgIData(oldp+1,(__VdtypeVar[14]),32);
    bufp->chgIData(oldp+2,(__VdtypeVar[13]),32);
    bufp->chgIData(oldp+3,(__VdtypeVar[12]),32);
    bufp->chgIData(oldp+4,(__VdtypeVar[11]),32);
    bufp->chgIData(oldp+5,(__VdtypeVar[10]),32);
    bufp->chgIData(oldp+6,(__VdtypeVar[9]),32);
    bufp->chgIData(oldp+7,(__VdtypeVar[8]),32);
    bufp->chgIData(oldp+8,(__VdtypeVar[7]),32);
    bufp->chgIData(oldp+9,(__VdtypeVar[6]),32);
    bufp->chgIData(oldp+10,(__VdtypeVar[5]),32);
    bufp->chgIData(oldp+11,(__VdtypeVar[4]),32);
    bufp->chgIData(oldp+12,(__VdtypeVar[3]),32);
    bufp->chgIData(oldp+13,(__VdtypeVar[2]),32);
    bufp->chgIData(oldp+14,(__VdtypeVar[1]),32);
    bufp->chgIData(oldp+15,(__VdtypeVar[0]),32);
}

void Vnpc_sim_top___024root__trace_chg_dtype____2(Vnpc_sim_top___024root* vlSelf, VerilatedVcd::Buffer* bufp, uint32_t offset, const VlUnpacked<IData/*25:0*/, 16>& __VdtypeVar) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root__trace_chg_dtype____2\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode +  offset);
    bufp->chgIData(oldp+0,(__VdtypeVar[15]),26);
    bufp->chgIData(oldp+1,(__VdtypeVar[14]),26);
    bufp->chgIData(oldp+2,(__VdtypeVar[13]),26);
    bufp->chgIData(oldp+3,(__VdtypeVar[12]),26);
    bufp->chgIData(oldp+4,(__VdtypeVar[11]),26);
    bufp->chgIData(oldp+5,(__VdtypeVar[10]),26);
    bufp->chgIData(oldp+6,(__VdtypeVar[9]),26);
    bufp->chgIData(oldp+7,(__VdtypeVar[8]),26);
    bufp->chgIData(oldp+8,(__VdtypeVar[7]),26);
    bufp->chgIData(oldp+9,(__VdtypeVar[6]),26);
    bufp->chgIData(oldp+10,(__VdtypeVar[5]),26);
    bufp->chgIData(oldp+11,(__VdtypeVar[4]),26);
    bufp->chgIData(oldp+12,(__VdtypeVar[3]),26);
    bufp->chgIData(oldp+13,(__VdtypeVar[2]),26);
    bufp->chgIData(oldp+14,(__VdtypeVar[1]),26);
    bufp->chgIData(oldp+15,(__VdtypeVar[0]),26);
}

void Vnpc_sim_top___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root__trace_cleanup\n"); );
    // Body
    Vnpc_sim_top___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vnpc_sim_top___024root*>(voidSelf);
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[2U] = 0U;
}
