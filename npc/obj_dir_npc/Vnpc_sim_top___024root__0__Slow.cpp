// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vnpc_sim_top.h for the primary calling header

#include "Vnpc_sim_top__pch.h"

VL_ATTR_COLD void Vnpc_sim_top___024root___eval_static(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_static\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data = 0;
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__byte_data = 0;
    }
    {
        // Inlined CFunc: __Vm_traceActivitySetAll
        vlSelfRef.__Vm_traceActivity[0U] = 1U;
        vlSelfRef.__Vm_traceActivity[1U] = 1U;
        vlSelfRef.__Vm_traceActivity[2U] = 1U;
    }
    vlSelfRef.__Vtrigprevexpr___TOP__clock__0 = vlSelfRef.clock;
    vlSelfRef.__Vtrigprevexpr___TOP__reset__0 = vlSelfRef.reset;
    vlSelfRef.__Vtrigprevexpr___TOP__clock__1 = vlSelfRef.clock;
}

VL_ATTR_COLD void Vnpc_sim_top___024root___eval_initial(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_initial\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_initial__TOP
        vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__load_fault = 0U;
    }
    {
        // Inlined CFunc: __Vm_traceActivitySetAll
        vlSelfRef.__Vm_traceActivity[0U] = 1U;
        vlSelfRef.__Vm_traceActivity[1U] = 1U;
        vlSelfRef.__Vm_traceActivity[2U] = 1U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vnpc_sim_top___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vnpc_sim_top___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);
VL_ATTR_COLD void Vnpc_sim_top___024root___stl_sequent__TOP__0(Vnpc_sim_top___024root* vlSelf);

VL_ATTR_COLD bool Vnpc_sim_top___024root___eval_stl(Vnpc_sim_top___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_stl\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vnpc_sim_top___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vnpc_sim_top___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vnpc_sim_top___024root___stl_sequent__TOP__0(vlSelf);
                {
                    // Inlined CFunc: __Vm_traceActivitySetAll
                    vlSelfRef.__Vm_traceActivity[0U] = 1U;
                    vlSelfRef.__Vm_traceActivity[1U] = 1U;
                    vlSelfRef.__Vm_traceActivity[2U] = 1U;
                }
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__stl(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_dump_triggers__stl\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vnpc_sim_top___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vnpc_sim_top___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__ico(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_dump_triggers__ico\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vnpc_sim_top___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vnpc_sim_top___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__act(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_dump_triggers__act\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vnpc_sim_top___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__nba(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_dump_triggers__nba\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vnpc_sim_top___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__obs(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_dump_triggers__obs\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vnpc_sim_top___024root___eval_dump_triggers__react(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_dump_triggers__react\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vnpc_sim_top___024root___eval_final(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___eval_final\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vnpc_sim_top___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vnpc_sim_top___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vnpc_sim_top___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___trigger_anySet__stl\n"); );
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

void Vnpc_sim_top___024root____Vdpiimwrap_npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__set_npc_state_TOP(IData/*31:0*/ state);

VL_ATTR_COLD void Vnpc_sim_top___024root___stl_sequent__TOP__0(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___stl_sequent__TOP__0\n"); );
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
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__io_master_rlast 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__r_beat_q) 
           == (IData)(vlSelfRef.npc_sim_top__DOT__r_len_q));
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
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_arready 
        = (1U & (~ ((IData)(vlSelfRef.reset) | (IData)(vlSelfRef.npc_sim_top__DOT__r_busy))));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__clint_rdata
            : vlSelfRef.npc_sim_top__DOT__r_data_q);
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
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst 
        = ((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state))
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg
            : 0x00000013U);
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
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__choose_m1 
        = ((~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant) 
               & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid))) 
           & ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid) 
              | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req)));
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
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2 
        = (((3U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))
             ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__csr_rdata
             : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__alu_in2) 
           & (- (IData)((1U & (~ ((1U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__csr_funct3)) 
                                  & (3U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__wb_src))))))));
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2 = ((4U 
                                                 == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state)) 
                                                & (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire));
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
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done 
        = ((0U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))
            ? ((~ ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_we) 
                   | (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__mem_re))) 
               & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)))
            : ((2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state))
                ? (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire)
                : (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_2)));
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
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done) 
           & (2U == (IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state)));
    vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr 
        = ((IData)(vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid)
            ? vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr
            : vlSelfRef.npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr);
}

bool Vnpc_sim_top___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vnpc_sim_top___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vnpc_sim_top___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @( clock)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @( reset)\n");
    }
    if ((1U & (IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vnpc_sim_top___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vnpc_sim_top___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vnpc_sim_top___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge clock)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(negedge clock)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vnpc_sim_top___024root___ctor_var_reset(Vnpc_sim_top___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vnpc_sim_top___024root___ctor_var_reset\n"); );
    Vnpc_sim_top__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->clock = 0;
    vlSelf->reset = 0;
    vlSelf->npc_sim_top__DOT__r_busy = 0;
    vlSelf->npc_sim_top__DOT__r_next_addr = 0;
    vlSelf->npc_sim_top__DOT__r_data_q = 0;
    vlSelf->npc_sim_top__DOT__r_len_q = 0;
    vlSelf->npc_sim_top__DOT__r_beat_q = 0;
    vlSelf->npc_sim_top__DOT__r_id_q = 0;
    vlSelf->npc_sim_top__DOT__w_resp_busy = 0;
    vlSelf->npc_sim_top__DOT__aw_seen = 0;
    vlSelf->npc_sim_top__DOT__w_seen = 0;
    vlSelf->npc_sim_top__DOT__aw_addr_q = 0;
    vlSelf->npc_sim_top__DOT__w_data_q = 0;
    vlSelf->npc_sim_top__DOT__aw_id_q = 0;
    vlSelf->npc_sim_top__DOT__w_strb_q = 0;
    vlSelf->npc_sim_top__DOT__aw_now = 0;
    vlSelf->npc_sim_top__DOT__w_now = 0;
    vlSelf->npc_sim_top__DOT__eff_waddr = 0;
    vlSelf->npc_sim_top__DOT__eff_wdata = 0;
    vlSelf->npc_sim_top__DOT__eff_wstrb = 0;
    vlSelf->npc_sim_top__DOT__eff_wid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__io_master_rlast = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__next_pc = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__alu_in1 = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__alu_in2 = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__alu_op = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__reg_write_en = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__pc_src = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__wb_src = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__csr_addr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__csr_write_en = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ecall_taken = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__mret_taken = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__csr_funct3 = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ifu_fault = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__mem_we = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__mem_type = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__mem_re = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_araddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_rdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_awaddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_wdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_wstrb = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_rresp = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_bresp = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_arvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_arready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_rvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_rready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_awvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_awready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_wvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_wready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_bvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s0_bready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_araddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_rdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_awaddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_wdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_wstrb = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_rresp = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_bresp = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_arvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_arready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_rvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_rready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_awvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_awready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_wvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_wready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_bvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s1_bready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_araddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_rdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_awaddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_wdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_wstrb = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_rresp = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_bresp = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_arvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_arready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_rvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_rready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_awvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_awready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_wvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_wready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_bvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__s2_bready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_araddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_rdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_awaddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_wdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_wstrb = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_rresp = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_bresp = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_arvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_arready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_rvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_rready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_awvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_awready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_wvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_wready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_bvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__se_bready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__clint_rdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__mem_rdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__commit_valid_reg = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__dbg_i = 0;
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf[__Vi0] = 0;
    }
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__i = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__csr_rdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mtvec = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mepc = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mcause = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__load_fault = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_fire = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_fire = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2 = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__i_imm = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__awready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__wready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__aw_got = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__w_got = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_arready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_rvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_bvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_wr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_rready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_rready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_bready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arsize = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__choose_m1 = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__r_done = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__b_done = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_data_q = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q = 0;
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr[__Vi0] = 0;
    }
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__valid_arr = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_cacheable = 0;
    vlSelf->npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_hit = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_1 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_2 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_3 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_5 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_7 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_8 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_9 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_10 = 0;
    vlSelf->__VdfgRegularize_h6e95ff9d_0_11 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VicoTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__clock__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__reset__0 = 0;
    vlSelf->__VicoDidInit = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__clock__1 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
