// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vnpc_sim_top.h for the primary calling header

#include "Vnpc_sim_top__pch.h"

extern "C" int npc_pmem_read(int raddr);

void Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__npc_pmem_read_TOP(IData/*31:0*/ raddr, IData/*31:0*/ &npc_pmem_read__Vfuncrtn) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__npc_pmem_read_TOP\n"); );
    // Body
    int raddr__Vcvt;
    raddr__Vcvt = raddr;
    int npc_pmem_read__Vfuncrtn__Vcvt;
    npc_pmem_read__Vfuncrtn__Vcvt = npc_pmem_read(raddr__Vcvt);
    npc_pmem_read__Vfuncrtn = (npc_pmem_read__Vfuncrtn__Vcvt);
}

extern "C" void npc_pmem_write(int waddr, int wdata, char wmask);

void Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__npc_pmem_write_TOP(IData/*31:0*/ waddr, IData/*31:0*/ wdata, CData/*7:0*/ wmask) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__npc_pmem_write_TOP\n"); );
    // Body
    int waddr__Vcvt;
    waddr__Vcvt = waddr;
    int wdata__Vcvt;
    wdata__Vcvt = wdata;
    char wmask__Vcvt;
    wmask__Vcvt = wmask;
    npc_pmem_write(waddr__Vcvt, wdata__Vcvt, wmask__Vcvt);
}

extern "C" void set_npc_state(int state);

void Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__set_npc_state_TOP(IData/*31:0*/ state) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__set_npc_state_TOP\n"); );
    // Body
    int state__Vcvt;
    state__Vcvt = state;
    set_npc_state(state__Vcvt);
}

void Vnpc_sim_top___024root___eval_sample(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_sample\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vnpc_sim_top___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vnpc_sim_top___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 2> &in);
void Vnpc_sim_top___024root___ico_sequent__TOP__0(Vnpc_sim_top___024root* vlSelf);

bool Vnpc_sim_top___024root___eval_ico(Vnpc_sim_top___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_ico\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VicoExecute;
    // Body
    vlSelfRef.__VicoTriggered[1U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[1U]) 
                                     | (IData)((IData)(firstIteration)));
    {
        // Inlined CFunc: _eval_triggers_vec__ico
        vlSelfRef.__VicoTriggered[0U] = (QData)((IData)(
                                                        ((((IData)(vlSelfRef.reset) 
                                                           != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__reset__0)) 
                                                          << 1U) 
                                                         | ((IData)(vlSelfRef.clock) 
                                                            != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__clock__0)))));
        vlSelfRef.__Vtrigprevexpr___TOP__clock__0 = vlSelfRef.clock;
        vlSelfRef.__Vtrigprevexpr___TOP__reset__0 = vlSelfRef.reset;
        if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.__VicoDidInit)))))) {
            vlSelfRef.__VicoDidInit = 1U;
            vlSelfRef.__VicoTriggered[0U] = (1ULL | vlSelfRef.__VicoTriggered[0U]);
            vlSelfRef.__VicoTriggered[0U] = (2ULL | vlSelfRef.__VicoTriggered[0U]);
        }
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vnpc_sim_top___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    __VicoExecute = Vnpc_sim_top___024root___trigger_anySet__ico(vlSelfRef.__VicoTriggered);
    if (__VicoExecute) {
        {
            // Inlined CFunc: _eval_body__ico
            if ((2ULL & vlSelfRef.__VicoTriggered[0U])) {
                Vnpc_sim_top___024root___ico_sequent__TOP__0(vlSelf);
                vlSelfRef.__Vm_traceActivity[1U] = 1U;
            }
        }
    }
    return (__VicoExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vnpc_sim_top___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
void Vnpc_sim_top___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);

bool Vnpc_sim_top___024root___eval_act(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_act\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((((~ (IData)(vlSelfRef.clock)) 
                                                           & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__clock__1)) 
                                                          << 1U) 
                                                         | ((IData)(vlSelfRef.clock) 
                                                            & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__clock__1))))));
        vlSelfRef.__Vtrigprevexpr___TOP__clock__1 = vlSelfRef.clock;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vnpc_sim_top___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vnpc_sim_top___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    return (0U);
}

bool Vnpc_sim_top___024root___eval_inact(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_inact\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vnpc_sim_top___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vnpc_sim_top___024root___nba_sequent__TOP__0(Vnpc_sim_top___024root* vlSelf);
void Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_state_TOP____024unit(CData/*0:0*/ commit_valid, IData/*31:0*/ pc, IData/*31:0*/ mstatus, IData/*31:0*/ mtvec, IData/*31:0*/ mepc, IData/*31:0*/ mcause);
void Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_gpr_TOP____024unit(IData/*31:0*/ idx, IData/*31:0*/ val);
void Vnpc_sim_top___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vnpc_sim_top___024root___eval_nba(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_nba\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vnpc_sim_top___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vnpc_sim_top___024root___nba_sequent__TOP__0(vlSelf);
                vlSelfRef.__Vm_traceActivity[2U] = 1U;
            }
            if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__1
                    if (vlSelfRef.reset) {
                        Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_state_TOP____024unit(0U, 0x80000000U, 0x00001800U, 0U, 0U, 0U);
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i = 0U;
                        while (VL_GTS_III(32, 0x00000010U, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i)) {
                            Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_gpr_TOP____024unit(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i, 0U);
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i 
                                = ((IData)(1U) + vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i);
                        }
                    } else {
                        Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_state_TOP____024unit(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__commit_valid_reg, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mtvec, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mepc, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mcause);
                        if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__commit_valid_reg) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i = 0U;
                            while (VL_GTS_III(32, 0x00000010U, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i)) {
                                Vnpc_sim_top___024unit____Vdpiimwrap_dpi_sync_gpr_TOP____024unit(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf
                                                                                [
                                                                                (0x0000000fU 
                                                                                & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i)]);
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i 
                                    = ((IData)(1U) 
                                       + vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__dbg_i);
                            }
                        }
                    }
                }
            }
        }
        Vnpc_sim_top___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vnpc_sim_top___024root___eval_obs(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_obs\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vnpc_sim_top___024root___eval_react(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_react\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vnpc_sim_top___024root___eval_postponed(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_postponed\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool Vnpc_sim_top___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___trigger_anySet__ico\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((2U > n));
    return (0U);
}

void Vnpc_sim_top___024root___ico_sequent__TOP__0(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___ico_sequent__TOP__0\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arready 
        = ((~ (IData)(vlSelfRef.reset)) & (0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (3U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready 
        = ((~ (IData)(vlSelfRef.reset)) & (1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_arready 
        = (1U & (~ ((IData)(vlSelfRef.reset) | (IData)(vlSelfRef.npc_sim_top__DOT__r_busy))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_rready 
        = ((~ (IData)(vlSelfRef.reset)) & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_rready 
        = ((~ (IData)(vlSelfRef.reset)) & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_rvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__r_busy));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_bready 
        = ((~ (IData)(vlSelfRef.reset)) & (4U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10 = ((IData)(vlSelfRef.reset) 
                                                 | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_bvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__w_resp_busy));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11 = ((IData)(vlSelfRef.reset) 
                                                 | (IData)(vlSelfRef.npc_sim_top__DOT__w_resp_busy));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5 = ((~ (IData)(vlSelfRef.reset)) 
                                                & (1U 
                                                   == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1 = ((~ (IData)(vlSelfRef.reset)) 
                                                & (3U 
                                                   == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7 = ((~ (IData)(vlSelfRef.reset)) 
                                                & (2U 
                                                   == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3 = ((~ (IData)(vlSelfRef.reset)) 
                                                & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__awready 
        = (1U & (~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__aw_got) 
                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__wready 
        = (1U & (~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__w_got) 
                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready 
        = (1U & (~ ((IData)(vlSelfRef.npc_sim_top__DOT__aw_seen) 
                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready 
        = (1U & (~ ((IData)(vlSelfRef.npc_sim_top__DOT__w_seen) 
                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9 = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write)) 
                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8 = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write) 
                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid) 
           | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid));
    if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_rready;
    } else {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_rready));
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr
            : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q);
    if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wdata;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb 
            = (0x0000000fU & ((- (IData)((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we))) 
                              & (((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))
                                   ? ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)
                                       ? 0x0cU : 3U)
                                   : (((IData)(1U) 
                                       << (3U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)) 
                                      & (- (IData)(
                                                   (2U 
                                                    == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type)))))) 
                                 | (- (IData)((0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type)))))));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr;
    } else {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr = 0U;
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready 
        = ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr))) 
           && ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_bready)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid 
        = ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr))) 
           && ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid 
        = ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr))) 
           && ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_wr 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__choose_m1 
        = ((~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid))) 
           & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid) 
              | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req)));
    if (vlSelfRef.npc_sim_top__DOT__w_seen) {
        vlSelfRef.npc_sim_top__DOT__eff_wdata = vlSelfRef.npc_sim_top__DOT__w_data_q;
        vlSelfRef.npc_sim_top__DOT__eff_wstrb = vlSelfRef.npc_sim_top__DOT__w_strb_q;
    } else {
        vlSelfRef.npc_sim_top__DOT__eff_wdata = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata;
        vlSelfRef.npc_sim_top__DOT__eff_wstrb = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb;
    }
    vlSelfRef.npc_sim_top__DOT__eff_waddr = ((IData)(vlSelfRef.npc_sim_top__DOT__aw_seen)
                                              ? vlSelfRef.npc_sim_top__DOT__aw_addr_q
                                              : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr);
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr
            : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr);
    if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_arready;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_rvalid;
    } else {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready 
            = ((~ ((IData)(vlSelfRef.reset) | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending))) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd) 
               & ((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending)));
    }
    if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_wr) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_bvalid;
    } else {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__awready) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__wready) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr) 
               & ((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending)));
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__r_done 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid) 
           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire 
        = (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid) 
            & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd)) 
           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_rready));
    vlSelfRef.npc_sim_top__DOT__aw_now = ((IData)(vlSelfRef.npc_sim_top__DOT__aw_seen) 
                                          | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready) 
                                             & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid)));
    vlSelfRef.npc_sim_top__DOT__w_now = ((IData)(vlSelfRef.npc_sim_top__DOT__w_seen) 
                                         | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready) 
                                            & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_fire 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid) 
           & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready) 
              & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_fire 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid) 
           & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready) 
              & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__b_done 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid) 
           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire 
        = (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid) 
            & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)) 
           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_bready));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2 = ((4U 
                                                 == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)) 
                                                & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done 
        = ((0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))
            ? ((~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we) 
                   | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_re))) 
               & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)))
            : ((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))
                ? (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire)
                : (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done) 
           & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)));
}

bool Vnpc_sim_top___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___trigger_anySet__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

extern "C" void difftest_skip_mmio();
void Vnpc_sim_top___024unit____Vdpiimwrap_trace_inst_TOP____024unit(IData/*31:0*/ pc, IData/*31:0*/ inst, IData/*31:0*/ next_pc);
void Vnpc_sim_top___024unit____Vdpiimwrap_trace_mem_TOP____024unit(CData/*0:0*/ is_write, IData/*31:0*/ addr, IData/*31:0*/ data, IData/*31:0*/ len);
void Vnpc_sim_top___024unit____Vdpiimwrap_perf_lsu_tick_TOP____024unit(IData/*31:0*/ lsu_state, CData/*0:0*/ exec_valid, CData/*0:0*/ mem_re, CData/*0:0*/ mem_we, CData/*0:0*/ r_fire, CData/*0:0*/ b_fire, IData/*31:0*/ addr);
void Vnpc_sim_top___024unit____Vdpiimwrap_perf_ifu_tick_TOP____024unit(IData/*31:0*/ state, CData/*0:0*/ ar_fire, CData/*0:0*/ r_fire, CData/*0:0*/ inst_done, IData/*31:0*/ inst, IData/*31:0*/ pc);
extern const VlUnpacked<CData/*2:0*/, 128> Vnpc_sim_top__ConstPool__TABLE_hb518ed64_0;
extern const VlUnpacked<CData/*0:0*/, 128> Vnpc_sim_top__ConstPool__TABLE_hcf058c02_0;
extern const VlUnpacked<CData/*0:0*/, 128> Vnpc_sim_top__ConstPool__TABLE_h7f3e0bb5_0;
extern const VlUnpacked<CData/*0:0*/, 128> Vnpc_sim_top__ConstPool__TABLE_h0bb045f6_0;

void Vnpc_sim_top___024root___nba_sequent__TOP__0(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___nba_sequent__TOP__0\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __Vfunc_npc_sim_top__DOT__npc_pmem_read__0__Vfuncout;
    __Vfunc_npc_sim_top__DOT__npc_pmem_read__0__Vfuncout = 0;
    IData/*31:0*/ __Vfunc_npc_sim_top__DOT__npc_pmem_read__1__Vfuncout;
    __Vfunc_npc_sim_top__DOT__npc_pmem_read__1__Vfuncout = 0;
    CData/*6:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    CData/*0:0*/ __Vdly__npc_sim_top__DOT__r_busy;
    __Vdly__npc_sim_top__DOT__r_busy = 0;
    IData/*31:0*/ __Vdly__npc_sim_top__DOT__r_next_addr;
    __Vdly__npc_sim_top__DOT__r_next_addr = 0;
    CData/*7:0*/ __Vdly__npc_sim_top__DOT__r_beat_q;
    __Vdly__npc_sim_top__DOT__r_beat_q = 0;
    CData/*0:0*/ __Vdly__npc_sim_top__DOT__w_resp_busy;
    __Vdly__npc_sim_top__DOT__w_resp_busy = 0;
    QData/*63:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle = 0;
    IData/*31:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus = 0;
    CData/*2:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 0;
    CData/*0:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done = 0;
    CData/*0:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done = 0;
    IData/*31:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg = 0;
    CData/*1:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state = 0;
    QData/*63:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime = 0;
    CData/*0:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending = 0;
    CData/*0:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state = 0;
    CData/*0:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write = 0;
    CData/*1:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state = 0;
    CData/*0:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write = 0;
    CData/*1:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state = 0;
    CData/*0:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q = 0;
    IData/*31:0*/ __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q = 0;
    CData/*0:0*/ __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v0;
    __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v0 = 0;
    IData/*31:0*/ __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16;
    __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16 = 0;
    CData/*3:0*/ __VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16;
    __VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16 = 0;
    CData/*0:0*/ __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16;
    __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16 = 0;
    IData/*25:0*/ __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0;
    __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0 = 0;
    CData/*3:0*/ __VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0;
    __VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0 = 0;
    CData/*0:0*/ __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0;
    __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0 = 0;
    IData/*31:0*/ __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr__v0;
    __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr__v0 = 0;
    CData/*3:0*/ __VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr__v0;
    __VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr__v0 = 0;
    // Body
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending;
    if (((((~ (IData)(vlSelfRef.reset)) & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state))) 
          & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid) 
             | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid))) 
         & ((0x02000000U == (0xffff0000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr)) 
            | ((0x80000000U > vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr) 
               | (0x88000000U <= vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr))))) {
        {
            // Inlined CFunc: __Vdpiimwrap_npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__difftest_skip_mmio_TOP
            difftest_skip_mmio();
        }
    }
    __Vdly__npc_sim_top__DOT__r_next_addr = vlSelfRef.npc_sim_top__DOT__r_next_addr;
    __Vdly__npc_sim_top__DOT__r_beat_q = vlSelfRef.npc_sim_top__DOT__r_beat_q;
    __Vdly__npc_sim_top__DOT__r_busy = vlSelfRef.npc_sim_top__DOT__r_busy;
    __Vdly__npc_sim_top__DOT__w_resp_busy = vlSelfRef.npc_sim_top__DOT__w_resp_busy;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q;
    __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0 = 0U;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state;
    if (VL_UNLIKELY((((((~ (IData)(vlSelfRef.reset)) 
                        & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid)) 
                       & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready)) 
                      & (0U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q)))))) {
        VL_WRITEF_NX("\033[1;31m[Access Fault] IFU fetch error at pc = 0x%08x, rresp = %b\033[0m\n",2
                     , '#',32,vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg
                     , '#',2,(IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q));
        VL_FFLUSH_MT();}
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus;
    if (((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid))) {
        Vnpc_sim_top___024unit____Vdpiimwrap_trace_inst_TOP____024unit(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__next_pc);
    }
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state;
    __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v0 = 0U;
    __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16 = 0U;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg;
    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state;
    if ((1U & (~ (IData)(vlSelfRef.reset)))) {
        if ((((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we) 
              | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_re)) 
             & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done))) {
            Vnpc_sim_top___024unit____Vdpiimwrap_trace_mem_TOP____024unit(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr, 
                                                                          ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we)
                                                                            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wdata
                                                                            : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata), (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type));
        }
        Vnpc_sim_top___024unit____Vdpiimwrap_perf_lsu_tick_TOP____024unit(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state, 
                                                                          (2U 
                                                                           == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)), (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_re), vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we, (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire), vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr);
    }
    if ((1U & (~ (IData)(vlSelfRef.reset)))) {
        if (VL_UNLIKELY(((((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid) 
                           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready)) 
                          & (0U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q)))))) {
            VL_WRITEF_NX("\033[1;31m[Access Fault] IFU fetch error at pc = 0x%08x, rresp = %b\033[0m\n",2
                         , '#',32,vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg
                         , '#',2,(IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q));
            VL_FFLUSH_MT();}
        Vnpc_sim_top___024unit____Vdpiimwrap_perf_ifu_tick_TOP____024unit(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state, 
                                                                          ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arvalid) 
                                                                           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arready)), 
                                                                          ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid) 
                                                                           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready)), (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid), vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg);
    }
    __Vtableidx1 = (((((((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__wready) 
                         & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid) 
                            & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr))) 
                        << 3U) | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__w_got) 
                                  << 2U)) | ((((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__awready) 
                                               & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid) 
                                                  & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr))) 
                                              << 1U) 
                                             | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__aw_got))) 
                     << 3U) | ((((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready) 
                                 & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr)) 
                                << 2U) | (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending) 
                                           << 1U) | (IData)(vlSelfRef.reset))));
    if (vlSelfRef.reset) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__i = 0x00000010U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime = 0ULL;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle = 0ULL;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus = 0x00001800U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done = 0U;
        __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v0 = 1U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__clint_rdata = 0U;
    } else {
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime 
            = (1ULL + vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime);
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle 
            = (1ULL + vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle);
        if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid) {
            if ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken)))) {
                if ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mret_taken)))) {
                    if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_write_en) {
                        if ((0x0b00U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                            __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle 
                                = ((0xffffffff00000000ULL 
                                    & __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle) 
                                   | (IData)((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)));
                        } else if ((0x0b80U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                            __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle 
                                = ((0x00000000ffffffffULL 
                                    & __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle) 
                                   | ((QData)((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)) 
                                      << 0x00000020U));
                        }
                    }
                }
            }
            if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus 
                    = (0x00001800U | ((0xffffe000U 
                                       & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus) 
                                      | ((((0x0000000eU 
                                            & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus 
                                               >> 7U)) 
                                           | (1U & 
                                              (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus 
                                               >> 3U))) 
                                          << 7U) | 
                                         (0x00000077U 
                                          & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus))));
            } else if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mret_taken) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus 
                    = (0x00000080U | ((0xffffe000U 
                                       & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus) 
                                      | ((0x00000700U 
                                          & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus) 
                                         | ((0x00000070U 
                                             & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus) 
                                            | ((8U 
                                                & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus 
                                                   >> 4U)) 
                                               | (7U 
                                                  & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus))))));
            } else if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_write_en) {
                if ((0x0b00U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                    if ((0x0b80U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                        if ((0x0305U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                            if ((0x0341U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                                if ((0x0342U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                                    if ((0x0300U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                                        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus 
                                            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if ((4U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))) {
            if ((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 0U;
            } else if ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 0U;
            } else if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 0U;
            }
        } else if ((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))) {
            if ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))) {
                if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_fire) {
                    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done = 1U;
                }
                if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_fire) {
                    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done = 1U;
                }
                if ((((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done) 
                      | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_fire)) 
                     & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done) 
                        | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_fire)))) {
                    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done = 0U;
                    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done = 0U;
                    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 4U;
                }
            } else if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 0U;
            }
        } else if ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))) {
            if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid) 
                 & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready) 
                    & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd)))) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 2U;
            }
        } else if ((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state))) {
            if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_re) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 1U;
            } else if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done = 0U;
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done = 0U;
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 3U;
            }
        }
        if (((((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken)) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en)) 
              & (0U != (0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                       >> 7U)))) & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid))) {
            __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16 
                = ((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))
                    ? ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))
                        ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__csr_rdata
                        : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata)
                    : ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))
                        ? ((IData)(4U) + vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg)
                        : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr));
            __VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16 
                = (0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                  >> 7U));
            __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16 = 1U;
        }
        if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending) {
            if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready) 
                 & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd))) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending = 0U;
            }
        } else if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid) 
                    & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd))) {
            __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending = 1U;
            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__clint_rdata 
                = ((4U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr)
                    ? (IData)((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime 
                               >> 0x20U)) : (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime));
        }
    }
    if (vlSelfRef.reset) {
        __Vdly__npc_sim_top__DOT__r_busy = 0U;
        __Vdly__npc_sim_top__DOT__r_next_addr = 0U;
        vlSelfRef.npc_sim_top__DOT__r_data_q = 0U;
        vlSelfRef.npc_sim_top__DOT__r_len_q = 0U;
        __Vdly__npc_sim_top__DOT__r_beat_q = 0U;
        vlSelfRef.npc_sim_top__DOT__r_id_q = 0U;
    } else if (vlSelfRef.npc_sim_top__DOT__r_busy) {
        if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_rvalid) 
             & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready) 
                & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd)))) {
            if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__io_master_rlast) {
                __Vdly__npc_sim_top__DOT__r_busy = 0U;
            } else {
                Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__npc_pmem_read_TOP(vlSelfRef.npc_sim_top__DOT__r_next_addr, __Vfunc_npc_sim_top__DOT__npc_pmem_read__0__Vfuncout);
                vlSelfRef.npc_sim_top__DOT__r_data_q 
                    = __Vfunc_npc_sim_top__DOT__npc_pmem_read__0__Vfuncout;
                __Vdly__npc_sim_top__DOT__r_next_addr 
                    = ((IData)(4U) + vlSelfRef.npc_sim_top__DOT__r_next_addr);
                __Vdly__npc_sim_top__DOT__r_beat_q 
                    = (0x000000ffU & ((IData)(1U) + (IData)(vlSelfRef.npc_sim_top__DOT__r_beat_q)));
            }
        }
    } else if ((((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid) 
                 & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd)) 
                & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_arready))) {
        __Vdly__npc_sim_top__DOT__r_busy = 1U;
        Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__npc_pmem_read_TOP(
                                                                                (0xfffffffcU 
                                                                                & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr), __Vfunc_npc_sim_top__DOT__npc_pmem_read__1__Vfuncout);
        vlSelfRef.npc_sim_top__DOT__r_data_q = __Vfunc_npc_sim_top__DOT__npc_pmem_read__1__Vfuncout;
        __Vdly__npc_sim_top__DOT__r_next_addr = ((IData)(4U) 
                                                 + 
                                                 (0xfffffffcU 
                                                  & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr));
        vlSelfRef.npc_sim_top__DOT__r_len_q = 0U;
        __Vdly__npc_sim_top__DOT__r_beat_q = 0U;
        vlSelfRef.npc_sim_top__DOT__r_id_q = 0U;
    }
    if (vlSelfRef.reset) {
        __Vdly__npc_sim_top__DOT__w_resp_busy = 0U;
        vlSelfRef.npc_sim_top__DOT__aw_seen = 0U;
        vlSelfRef.npc_sim_top__DOT__w_seen = 0U;
        vlSelfRef.npc_sim_top__DOT__aw_addr_q = 0U;
        vlSelfRef.npc_sim_top__DOT__w_data_q = 0U;
        vlSelfRef.npc_sim_top__DOT__aw_id_q = 0U;
        vlSelfRef.npc_sim_top__DOT__w_strb_q = 0U;
    } else if (vlSelfRef.npc_sim_top__DOT__w_resp_busy) {
        if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_bvalid) 
             & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready) 
                & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_wr)))) {
            __Vdly__npc_sim_top__DOT__w_resp_busy = 0U;
        }
    } else {
        if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid) 
             & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready))) {
            vlSelfRef.npc_sim_top__DOT__aw_addr_q = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr;
            vlSelfRef.npc_sim_top__DOT__aw_id_q = 0U;
            vlSelfRef.npc_sim_top__DOT__aw_seen = 1U;
        }
        if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid) 
             & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready))) {
            vlSelfRef.npc_sim_top__DOT__w_data_q = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata;
            vlSelfRef.npc_sim_top__DOT__w_strb_q = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb;
            vlSelfRef.npc_sim_top__DOT__w_seen = 1U;
        }
        if (((IData)(vlSelfRef.npc_sim_top__DOT__aw_now) 
             & (IData)(vlSelfRef.npc_sim_top__DOT__w_now))) {
            Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__npc_pmem_write_TOP(vlSelfRef.npc_sim_top__DOT__eff_waddr, vlSelfRef.npc_sim_top__DOT__eff_wdata, (IData)(vlSelfRef.npc_sim_top__DOT__eff_wstrb));
            vlSelfRef.npc_sim_top__DOT__aw_id_q = vlSelfRef.npc_sim_top__DOT__eff_wid;
            vlSelfRef.npc_sim_top__DOT__aw_seen = 0U;
            vlSelfRef.npc_sim_top__DOT__w_seen = 0U;
            __Vdly__npc_sim_top__DOT__w_resp_busy = 1U;
        }
    }
    if (vlSelfRef.reset) {
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mtvec = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mepc = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mcause = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg = 0x80000000U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg = 0x00000013U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ifu_fault = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__valid_arr = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q = 0U;
        __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_data_q = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q = 0U;
    } else {
        if ((0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state))) {
            if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__choose_m1) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state = 2U;
                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant = 1U;
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write 
                    = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req;
            } else if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state = 1U;
                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant = 0U;
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write = 0U;
            }
        } else if (((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state)) 
                    || (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state)))) {
            if ((((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write)) 
                  & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__r_done)) 
                 | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write) 
                    & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__b_done)))) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state = 0U;
            }
        } else {
            __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state = 0U;
        }
        if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state) {
            if ((((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write)) 
                  & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__r_done)) 
                 | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write) 
                    & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__b_done)))) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state = 0U;
            }
        } else if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid) 
                    | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid))) {
            __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state = 1U;
            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q 
                = (0x02000000U == (0xffff0000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr));
            __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write 
                = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid;
        }
        if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid) {
            if ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken)))) {
                if ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mret_taken)))) {
                    if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_write_en) {
                        if ((0x0b00U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                            if ((0x0b80U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                                if ((0x0305U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mtvec 
                                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr;
                                }
                            }
                        }
                    }
                }
            }
            if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken) {
                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mepc 
                    = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg;
                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mcause 
                    = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ifu_fault)
                        ? 1U : ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ecall_taken)
                                 ? 0x0000000bU : ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__load_fault)
                                                   ? 5U
                                                   : 7U)));
            } else if ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mret_taken)))) {
                if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_write_en) {
                    if ((0x0b00U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                        if ((0x0b80U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                            if ((0x0305U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                                if ((0x0341U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mepc 
                                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr;
                                }
                                if ((0x0341U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                                    if ((0x0342U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))) {
                                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mcause 
                                            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if ((0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state))) {
            if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arvalid) 
                 & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arready))) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state = 1U;
            }
        } else if ((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state))) {
            if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid) 
                 & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready))) {
                if ((0U != (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q))) {
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg = 0x00000013U;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ifu_fault = 1U;
                } else {
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg 
                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_data_q;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ifu_fault = 0U;
                }
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state = 2U;
            }
        } else if ((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state))) {
            if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                    = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__next_pc;
                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ifu_fault = 0U;
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state = 0U;
            }
        } else {
            __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg = 0x20000000U;
            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg = 0x00000013U;
            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ifu_fault = 0U;
            __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state = 0U;
        }
        if ((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state))) {
            if ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state))) {
                if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid) 
                     & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready))) {
                    __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state = 0U;
                }
            } else if ((((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid) 
                         & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd)) 
                        & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_rready))) {
                if ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q)))) {
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__valid_arr 
                        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__valid_arr) 
                           | (0x0000ffffU & ((IData)(1U) 
                                             << (0x0000000fU 
                                                 & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q 
                                                    >> 2U)))));
                    __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0 
                        = (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q 
                           >> 6U);
                    __VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0 
                        = (0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q 
                                          >> 2U));
                    __VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0 = 1U;
                    __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr__v0 
                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata;
                    __VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr__v0 
                        = (0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q 
                                          >> 2U));
                }
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state = 3U;
                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_data_q 
                    = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata;
                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q = 0U;
            }
        } else if ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state))) {
            if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid) 
                 & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready) 
                    & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd)))) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state = 2U;
            }
        } else if (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arready) 
                    & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arvalid))) {
            if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_hit) {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state = 3U;
                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_data_q 
                    = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr
                    [(0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                     >> 2U))];
                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q = 0U;
            } else {
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state = 1U;
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q 
                    = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg;
                __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q 
                    = (1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_cacheable)));
            }
        }
    }
    if ((0U != (1U & Vnpc_sim_top__ConstPool__TABLE_hb518ed64_0
                [__Vtableidx1]))) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__aw_got 
            = Vnpc_sim_top__ConstPool__TABLE_hcf058c02_0
            [__Vtableidx1];
    }
    if ((0U != (2U & Vnpc_sim_top__ConstPool__TABLE_hb518ed64_0
                [__Vtableidx1]))) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__w_got 
            = Vnpc_sim_top__ConstPool__TABLE_h7f3e0bb5_0
            [__Vtableidx1];
    }
    if ((0U != (4U & Vnpc_sim_top__ConstPool__TABLE_hb518ed64_0
                [__Vtableidx1]))) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending 
            = Vnpc_sim_top__ConstPool__TABLE_h0bb045f6_0
            [__Vtableidx1];
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__commit_valid_reg 
        = ((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state;
    if (__VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v0) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[0U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[1U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[2U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[3U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[4U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[5U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[6U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[7U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[8U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[9U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[10U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[11U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[12U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[13U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[14U] = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[15U] = 0U;
    }
    if (__VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[__VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16] 
            = __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf__v16;
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending;
    vlSelfRef.npc_sim_top__DOT__r_next_addr = __Vdly__npc_sim_top__DOT__r_next_addr;
    vlSelfRef.npc_sim_top__DOT__r_beat_q = __Vdly__npc_sim_top__DOT__r_beat_q;
    vlSelfRef.npc_sim_top__DOT__r_busy = __Vdly__npc_sim_top__DOT__r_busy;
    vlSelfRef.npc_sim_top__DOT__w_resp_busy = __Vdly__npc_sim_top__DOT__w_resp_busy;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state;
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10 = ((IData)(vlSelfRef.reset) 
                                                 | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_rready 
        = ((~ (IData)(vlSelfRef.reset)) & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_bready 
        = ((~ (IData)(vlSelfRef.reset)) & (4U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1 = ((~ (IData)(vlSelfRef.reset)) 
                                                & (3U 
                                                   == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__io_master_rlast 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__r_beat_q) 
           == (IData)(vlSelfRef.npc_sim_top__DOT__r_len_q));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_arready 
        = (1U & (~ ((IData)(vlSelfRef.reset) | (IData)(vlSelfRef.npc_sim_top__DOT__r_busy))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_rvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__r_busy));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_bvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__w_resp_busy));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11 = ((IData)(vlSelfRef.reset) 
                                                 | (IData)(vlSelfRef.npc_sim_top__DOT__w_resp_busy));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5 = ((~ (IData)(vlSelfRef.reset)) 
                                                & (1U 
                                                   == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7 = ((~ (IData)(vlSelfRef.reset)) 
                                                & (2U 
                                                   == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state)));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3 = ((~ (IData)(vlSelfRef.reset)) 
                                                & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__awready 
        = (1U & (~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__aw_got) 
                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__wready 
        = (1U & (~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__w_got) 
                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_10))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_1));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready 
        = (1U & (~ ((IData)(vlSelfRef.npc_sim_top__DOT__aw_seen) 
                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready 
        = (1U & (~ ((IData)(vlSelfRef.npc_sim_top__DOT__w_seen) 
                    | (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_11))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_7));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9 = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write)) 
                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8 = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write) 
                                                & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_3));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid) 
           | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready 
        = ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr))) 
           && ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_bready)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid 
        = ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr))) 
           && ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid 
        = ((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr))) 
           && ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_9));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_wr 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_8));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
        = ((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state))
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg
            : 0x00000013U);
    if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_wr) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_bvalid;
    } else {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid = 0U;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__awready) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__wready) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr) 
               & ((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending)));
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready 
        = ((~ (IData)(vlSelfRef.reset)) & (1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)));
    if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_arready;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_rvalid;
    } else {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready 
            = ((~ ((IData)(vlSelfRef.reset) | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending))) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd) 
               & ((~ (IData)(vlSelfRef.reset)) & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending)));
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__clint_rdata
            : vlSelfRef.npc_sim_top__DOT__r_data_q);
    if (__VdlySet__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr[__VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr__v0] 
            = __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr__v0;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr[__VdlyDim0__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0] 
            = __VdlyVal__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr__v0;
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd 
        = ((~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write)) 
           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
        = __Vdly__npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__i_imm 
        = (((- (IData)((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                        >> 0x0000001fU))) << 0x0000000cU) 
           | (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
              >> 0x00000014U));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data 
        = ((0U == (0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                  >> 0x0000000fU)))
            ? 0U : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf
           [(0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                            >> 0x0000000fU))]);
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data 
        = ((0U == (0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                  >> 0x00000014U)))
            ? 0U : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf
           [(0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                            >> 0x00000014U))]);
    vlSelfRef.npc_sim_top__DOT__aw_now = ((IData)(vlSelfRef.npc_sim_top__DOT__aw_seen) 
                                          | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready) 
                                             & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid)));
    vlSelfRef.npc_sim_top__DOT__w_now = ((IData)(vlSelfRef.npc_sim_top__DOT__w_seen) 
                                         | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready) 
                                            & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_fire 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid) 
           & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready) 
              & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_fire 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid) 
           & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready) 
              & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__b_done 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid) 
           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire 
        = (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid) 
            & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)) 
           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_bready));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire 
        = (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid) 
            & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd)) 
           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_rready));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arready 
        = ((~ (IData)(vlSelfRef.reset)) & (0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (3U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_rready 
        = ((~ (IData)(vlSelfRef.reset)) & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid 
        = ((~ (IData)(vlSelfRef.reset)) & (1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_cacheable 
        = ((3U == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                   >> 0x0000001cU)) | ((8U == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                               >> 0x0000001cU)) 
                                       | ((9U == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                                  >> 0x0000001cU)) 
                                          | ((0x0aU 
                                              == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                                  >> 0x0000001cU)) 
                                             | (0x0bU 
                                                == 
                                                (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                                 >> 0x0000001cU))))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_re = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_write_en = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ecall_taken = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mret_taken = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_funct3 = 0U;
    if ((0x00000040U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
        if ((0x00000020U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
            if ((0x00000010U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                              >> 3U)))) {
                    if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                  >> 2U)))) {
                        if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                                if ((0x00100073U == vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                                    Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__set_npc_state_TOP(0U);
                                } else if ((0x00000073U 
                                            == vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ecall_taken = 1U;
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_write_en = 1U;
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr = 0x0341U;
                                } else if ((0x30200073U 
                                            == vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mret_taken = 1U;
                                } else if (((((((1U 
                                                 == 
                                                 (7U 
                                                  & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                     >> 0x0000000cU))) 
                                                | (2U 
                                                   == 
                                                   (7U 
                                                    & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                       >> 0x0000000cU)))) 
                                               | (3U 
                                                  == 
                                                  (7U 
                                                   & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                      >> 0x0000000cU)))) 
                                              | (5U 
                                                 == 
                                                 (7U 
                                                  & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                     >> 0x0000000cU)))) 
                                             | (6U 
                                                == 
                                                (7U 
                                                 & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                    >> 0x0000000cU)))) 
                                            | (7U == 
                                               (7U 
                                                & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                   >> 0x0000000cU))))) {
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr 
                                        = (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                           >> 0x14U);
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_funct3 
                                        = (7U & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                 >> 0x0000000cU));
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_write_en 
                                        = (IData)((
                                                   (0U 
                                                    != 
                                                    (0x000f8000U 
                                                     & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) 
                                                   | ((1U 
                                                       == 
                                                       (7U 
                                                        & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                           >> 0x0000000cU))) 
                                                      | (5U 
                                                         == 
                                                         (7U 
                                                          & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                             >> 0x0000000cU))))));
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 1U;
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data;
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 7U;
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src = 3U;
                                }
                            }
                        }
                    }
                }
            } else if ((8U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                if ((4U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                    if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 1U;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src = 1U;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                                = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                                = ((((0x00000ffeU & 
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
                                            >> 0x00000014U))));
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src = 1U;
                        }
                    }
                }
            } else if ((4U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                    if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        if ((0U == (7U & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                          >> 0x0000000cU)))) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 1U;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src = 1U;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                                = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                                = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__i_imm;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src = 1U;
                        }
                    }
                }
            } else if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                    if ((0x00004000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        if ((0x00002000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            if ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                                if ((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data 
                                     >= vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data)) {
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src = 1U;
                                }
                            } else if ((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data 
                                        < vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data)) {
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src = 1U;
                            }
                        } else if ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            if (VL_GTES_III(32, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data)) {
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src = 1U;
                            }
                        } else if (VL_LTS_III(32, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data)) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src = 1U;
                        }
                    } else if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                         >> 0x0000000dU)))) {
                        if ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            if ((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data 
                                 != vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data)) {
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src = 1U;
                            }
                        } else if ((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data 
                                    == vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data)) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src = 1U;
                        }
                    }
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                        = (((- (IData)((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                        >> 0x0000001fU))) 
                            << 0x0000000dU) | ((((2U 
                                                  & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                     >> 0x0000001eU)) 
                                                 | (1U 
                                                    & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                       >> 7U))) 
                                                << 0x0000000bU) 
                                               | ((0x000007e0U 
                                                   & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                      >> 0x00000014U)) 
                                                  | (0x0000001eU 
                                                     & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                        >> 7U)))));
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
                }
            }
        }
    } else if ((0x00000020U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
        if ((0x00000010U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
            if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                          >> 3U)))) {
                if ((4U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                    if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 1U;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                                = (0xfffff000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst);
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 = 0U;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
                        }
                    }
                } else if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                    if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 1U;
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data;
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data;
                        if ((0x00004000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            if ((0x00002000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op 
                                    = ((0x00001000U 
                                        & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)
                                        ? 8U : 7U);
                            } else if ((0x00001000U 
                                        & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                                if ((0x20U == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                               >> 0x00000019U))) {
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0x0aU;
                                } else if ((0U == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                   >> 0x00000019U))) {
                                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 2U;
                                }
                            } else {
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 6U;
                            }
                        } else if ((0x00002000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op 
                                = ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)
                                    ? 4U : 5U);
                        } else if ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 3U;
                        } else if ((0U == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                           >> 0x00000019U))) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
                        } else if ((0x20U == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                              >> 0x00000019U))) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 1U;
                        }
                    }
                }
            }
        } else if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                             >> 3U)))) {
            if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                          >> 2U)))) {
                if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                    if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we = 1U;
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data;
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                            = (((- (IData)((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                            >> 0x0000001fU))) 
                                << 0x0000000cU) | (
                                                   (0x00000fe0U 
                                                    & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                       >> 0x00000014U)) 
                                                   | (0x0000001fU 
                                                      & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                         >> 7U))));
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
                        if ((0U == (7U & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                          >> 0x0000000cU)))) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type = 2U;
                        } else if ((1U == (7U & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                 >> 0x0000000cU)))) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type = 1U;
                        } else if ((2U == (7U & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                                 >> 0x0000000cU)))) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type = 0U;
                        }
                    }
                }
            }
        }
    } else if ((0x00000010U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
        if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                      >> 3U)))) {
            if ((4U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                    if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 1U;
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                            = (0xfffff000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst);
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg;
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
                    }
                }
            } else if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm 
                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__i_imm;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 1U;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data;
                    if ((0x00004000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        if ((0x00002000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            if ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                                    = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm;
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 8U;
                            } else {
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                                    = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm;
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 7U;
                            }
                        } else if ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            if ((0x10U == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                           >> 0x0000001aU))) {
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                                    = (0x0000001fU 
                                       & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                          >> 0x14U));
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0x0aU;
                            } else if ((0U == (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                               >> 0x0000001aU))) {
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                                    = (0x0000001fU 
                                       & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                          >> 0x14U));
                                vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 2U;
                            }
                        } else {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                                = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 6U;
                        }
                    } else if ((0x00002000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        if ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                                = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 4U;
                        } else {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                                = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm;
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 5U;
                        }
                    } else if ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                            = (0x0000001fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                              >> 0x14U));
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 3U;
                    } else {
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm;
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
                    }
                }
            }
        }
    } else if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                         >> 3U)))) {
        if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                      >> 2U)))) {
            if ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                if ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 1U;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_re = 1U;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2 
                        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__i_imm;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op = 0U;
                    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src = 2U;
                    if ((0x00004000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                      >> 0x0000000dU)))) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type 
                                = ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)
                                    ? 4U : 3U);
                        }
                    } else if ((0x00002000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)) {
                        if ((1U & (~ (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
                                      >> 0x0000000cU)))) {
                            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type = 0U;
                        }
                    } else {
                        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type 
                            = ((0x00001000U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst)
                                ? 1U : 2U);
                    }
                }
            }
        }
    }
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2 = ((4U 
                                                 == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)) 
                                                & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire));
    if (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_rready;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid;
    } else {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_rready));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid 
            = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid));
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__choose_m1 
        = ((~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid))) 
           & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid) 
              | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_hit 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_cacheable) 
           & (((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__valid_arr) 
               >> (0x0000000fU & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                  >> 2U))) & ((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                               >> 6U) 
                                              == vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr
                                              [(0x0000000fU 
                                                & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg 
                                                   >> 2U))])));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ifu_fault) 
           | ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__load_fault) 
              | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ecall_taken)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arsize 
        = ((((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type)) 
             | (4U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type)))
             ? 1U : 2U) & (- (IData)((1U & (~ ((2U 
                                                == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type)) 
                                               | (3U 
                                                  == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))))))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wdata 
        = (((0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))
             ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data
             : ((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))
                 ? ((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data 
                     << 0x00000010U) | (0x0000ffffU 
                                        & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data))
                 : (((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data 
                      << 0x00000018U) | ((0x00ff0000U 
                                          & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data 
                                             << 0x00000010U)) 
                                         | ((0x0000ff00U 
                                             & (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data 
                                                << 8U)) 
                                            | (0x000000ffU 
                                               & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data)))) 
                    & (- (IData)((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))))))) 
           & (- (IData)((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__csr_rdata 
        = ((0x0b00U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))
            ? (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle)
            : ((0x0b80U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))
                ? (IData)((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle 
                           >> 0x00000020U)) : ((0x0f11U 
                                                == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))
                                                ? 0x79737978U
                                                : (
                                                   (0x0f12U 
                                                    == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))
                                                    ? 0x0150be98U
                                                    : 
                                                   ((0x0305U 
                                                     == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))
                                                     ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mtvec
                                                     : 
                                                    ((0x0341U 
                                                      == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))
                                                      ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mepc
                                                      : 
                                                     ((0x0342U 
                                                       == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))
                                                       ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mcause
                                                       : 
                                                      (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus 
                                                       & (- (IData)(
                                                                    (0x0300U 
                                                                     == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_addr))))))))))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done 
        = ((0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))
            ? ((~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we) 
                   | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_re))) 
               & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)))
            : ((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))
                ? (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire)
                : (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__r_done 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid) 
           & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2 
        = (((3U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))
             ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__csr_rdata
             : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2) 
           & (- (IData)((1U & (~ ((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_funct3)) 
                                  & (3U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))))))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done) 
           & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wdata
            : 0U);
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr 
        = ((8U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
            ? (((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
                 ? (VL_SHIFTRS_III(32,32,5, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1, 
                                   (0x0000001fU & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2)) 
                    & (- (IData)((1U & (~ (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))))))
                 : ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
                     ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2
                     : (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2))) 
               & (- (IData)((1U & (~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op) 
                                      >> 2U)))))) : 
           ((4U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
             ? ((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
                 ? ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
                     ? (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        | vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2)
                     : (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        ^ vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2))
                 : ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
                     ? (1U & (- (IData)(VL_LTS_III(32, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1, vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2))))
                     : (1U & (- (IData)((vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                                         < vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2))))))
             : ((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
                 ? ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
                     ? (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        << (0x0000001fU & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2))
                     : (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        >> (0x0000001fU & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2)))
                 : ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_op))
                     ? (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        - vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2)
                     : (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in1 
                        + vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2)))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)
            ? (0x0000000fU & ((- (IData)((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we))) 
                              & (((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))
                                   ? ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)
                                       ? 0x0cU : 3U)
                                   : (((IData)(1U) 
                                       << (3U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)) 
                                      & (- (IData)(
                                                   (2U 
                                                    == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type)))))) 
                                 | (- (IData)((0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type)))))))
            : 0U);
    if (vlSelfRef.npc_sim_top__DOT__w_seen) {
        vlSelfRef.npc_sim_top__DOT__eff_wdata = vlSelfRef.npc_sim_top__DOT__w_data_q;
        vlSelfRef.npc_sim_top__DOT__eff_wstrb = vlSelfRef.npc_sim_top__DOT__w_strb_q;
    } else {
        vlSelfRef.npc_sim_top__DOT__eff_wdata = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata;
        vlSelfRef.npc_sim_top__DOT__eff_wstrb = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb;
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr
            : 0U);
    if (vlSelfRef.npc_sim_top__DOT__aw_seen) {
        vlSelfRef.npc_sim_top__DOT__eff_wid = vlSelfRef.npc_sim_top__DOT__aw_id_q;
        vlSelfRef.npc_sim_top__DOT__eff_waddr = vlSelfRef.npc_sim_top__DOT__aw_addr_q;
    } else {
        vlSelfRef.npc_sim_top__DOT__eff_wid = 0U;
        vlSelfRef.npc_sim_top__DOT__eff_waddr = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr;
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata 
        = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data = 0U;
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__byte_data = 0U;
    if ((4U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))) {
        if ((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))) {
            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata 
                = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata;
        } else if ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))) {
            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata 
                = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata;
        } else {
            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data 
                = (0x0000ffffU & ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)
                                   ? (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata 
                                      >> 0x10U) : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata));
            vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata 
                = ((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))
                    ? (((- (IData)((1U & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data) 
                                          >> 0x0fU)))) 
                        << 0x00000010U) | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data))
                    : (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data));
        }
    } else if ((2U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__byte_data 
            = (0x000000ffU & ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)
                               ? ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)
                                   ? (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata 
                                      >> 0x18U) : (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata 
                                                   >> 0x10U))
                               : ((1U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)
                                   ? (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata 
                                      >> 8U) : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata)));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata 
            = ((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))
                ? (((- (IData)((1U & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__byte_data) 
                                      >> 7U)))) << 8U) 
                   | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__byte_data))
                : (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__byte_data));
    } else if ((1U & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))) {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data 
            = (0x0000ffffU & ((2U & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)
                               ? (vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata 
                                  >> 0x10U) : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata));
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata 
            = ((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_type))
                ? (((- (IData)((1U & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data) 
                                      >> 0x0fU)))) 
                    << 0x00000010U) | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data))
                : (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data));
    } else {
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_rdata 
            = vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata;
    }
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__next_pc 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mtvec
            : ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mret_taken)
                ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mepc
                : ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__pc_src)
                    ? (0xfffffffeU & vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr)
                    : ((IData)(4U) + vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr
            : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q);
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr
            : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr);
}

void Vnpc_sim_top___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vnpc_sim_top___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

#ifdef VL_DEBUG
void Vnpc_sim_top___024root___eval_debug_assertions(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_debug_assertions\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (VL_UNLIKELY(((vlSelfRef.clock & 0xfeU)))) {
        Verilated::overWidthError("clock");
    }
    if (VL_UNLIKELY(((vlSelfRef.reset & 0xfeU)))) {
        Verilated::overWidthError("reset");
    }
}
#endif  // VL_DEBUG
