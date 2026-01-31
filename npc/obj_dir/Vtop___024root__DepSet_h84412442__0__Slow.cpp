// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop.h for the primary calling header

#include "verilated.h"
#include "verilated_dpi.h"

#include "Vtop__Syms.h"
#include "Vtop___024root.h"

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtop___024root___dump_triggers__stl(Vtop___024root* vlSelf);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtop___024root___eval_triggers__stl(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___eval_triggers__stl\n"); );
    // Body
    vlSelf->__VstlTriggered.at(0U) = (0U == vlSelf->__VstlIterCount);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtop___024root___dump_triggers__stl(vlSelf);
    }
#endif
}

void Vtop___024unit____Vdpiimwrap_pmem_read_TOP____024unit(IData/*31:0*/ raddr, IData/*31:0*/ &pmem_read__Vfuncrtn);
void Vtop___024root____Vdpiimwrap_top__DOT__my_idu__DOT__set_npc_state_TOP(IData/*31:0*/ state);

VL_ATTR_COLD void Vtop___024root___stl_sequent__TOP__0(Vtop___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root___stl_sequent__TOP__0\n"); );
    // Body
    vlSelf->a0_debug = vlSelf->top__DOT__my_rf__DOT__rf
        [0xaU];
    vlSelf->pc = vlSelf->top__DOT__pc_reg;
    Vtop___024unit____Vdpiimwrap_pmem_read_TOP____024unit(vlSelf->top__DOT__pc_reg, vlSelf->__Vfunc_pmem_read__0__Vfuncout);
    vlSelf->top__DOT__inst = vlSelf->__Vfunc_pmem_read__0__Vfuncout;
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x1fU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x1fU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x1eU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x1eU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x1dU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x1dU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x1cU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x1cU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x1bU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x1bU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x1aU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x1aU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x19U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x19U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x18U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x18U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x17U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x17U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x16U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x16U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x15U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x15U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x14U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x14U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x13U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x13U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x12U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x12U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x11U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x11U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0x10U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0x10U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0xfU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0xfU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0xeU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0xeU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0xdU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0xdU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0xcU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0xcU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0xbU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0xbU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0xaU] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0xaU];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[9U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[9U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[8U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[8U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[7U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[7U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[6U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[6U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[5U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[5U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[4U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[4U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[3U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[3U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[2U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[2U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[1U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[1U];
    vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0U] 
        = vlSelf->top__DOT__my_rf__DOT__rf[0U];
    vlSelf->top__DOT__rs2_data = ((0U == (0x1fU & (vlSelf->top__DOT__inst 
                                                   >> 0x14U)))
                                   ? 0U : vlSelf->top__DOT__my_rf__DOT__rf
                                  [(0x1fU & (vlSelf->top__DOT__inst 
                                             >> 0x14U))]);
    vlSelf->rs1_data_debug = ((0U == (0x1fU & (vlSelf->top__DOT__inst 
                                               >> 0xfU)))
                               ? 0U : vlSelf->top__DOT__my_rf__DOT__rf
                              [(0x1fU & (vlSelf->top__DOT__inst 
                                         >> 0xfU))]);
    vlSelf->rf_debug[0x1fU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x1fU];
    vlSelf->rf_debug[0x1eU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x1eU];
    vlSelf->rf_debug[0x1dU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x1dU];
    vlSelf->rf_debug[0x1cU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x1cU];
    vlSelf->rf_debug[0x1bU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x1bU];
    vlSelf->rf_debug[0x1aU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x1aU];
    vlSelf->rf_debug[0x19U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x19U];
    vlSelf->rf_debug[0x18U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x18U];
    vlSelf->rf_debug[0x17U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x17U];
    vlSelf->rf_debug[0x16U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x16U];
    vlSelf->rf_debug[0x15U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x15U];
    vlSelf->rf_debug[0x14U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x14U];
    vlSelf->rf_debug[0x13U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x13U];
    vlSelf->rf_debug[0x12U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x12U];
    vlSelf->rf_debug[0x11U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x11U];
    vlSelf->rf_debug[0x10U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0x10U];
    vlSelf->rf_debug[0xfU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0xfU];
    vlSelf->rf_debug[0xeU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0xeU];
    vlSelf->rf_debug[0xdU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0xdU];
    vlSelf->rf_debug[0xcU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0xcU];
    vlSelf->rf_debug[0xbU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0xbU];
    vlSelf->rf_debug[0xaU] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0xaU];
    vlSelf->rf_debug[9U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [9U];
    vlSelf->rf_debug[8U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [8U];
    vlSelf->rf_debug[7U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [7U];
    vlSelf->rf_debug[6U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [6U];
    vlSelf->rf_debug[5U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [5U];
    vlSelf->rf_debug[4U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [4U];
    vlSelf->rf_debug[3U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [3U];
    vlSelf->rf_debug[2U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [2U];
    vlSelf->rf_debug[1U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [1U];
    vlSelf->rf_debug[0U] = vlSelf->top__DOT____Vcellout__my_rf__rf_debug
        [0U];
    vlSelf->top__DOT__imm = 0U;
    vlSelf->top__DOT__reg_write_en = 0U;
    vlSelf->top__DOT__alu_in1 = vlSelf->rs1_data_debug;
    vlSelf->top__DOT__alu_in2 = 0U;
    vlSelf->top__DOT__pc_src = 0U;
    vlSelf->top__DOT__wb_src = 0U;
    vlSelf->top__DOT__mem_we = 0U;
    vlSelf->top__DOT__mem_re = 0U;
    vlSelf->top__DOT__mem_type = 0U;
    if ((0x40U & vlSelf->top__DOT__inst)) {
        if ((0x20U & vlSelf->top__DOT__inst)) {
            if ((0x10U & vlSelf->top__DOT__inst)) {
                if ((1U & (~ (vlSelf->top__DOT__inst 
                              >> 3U)))) {
                    if ((1U & (~ (vlSelf->top__DOT__inst 
                                  >> 2U)))) {
                        if ((2U & vlSelf->top__DOT__inst)) {
                            if ((1U & vlSelf->top__DOT__inst)) {
                                if ((0x100073U == vlSelf->top__DOT__inst)) {
                                    Vtop___024root____Vdpiimwrap_top__DOT__my_idu__DOT__set_npc_state_TOP(0U);
                                }
                            }
                        }
                    }
                }
            } else if ((1U & (~ (vlSelf->top__DOT__inst 
                                 >> 3U)))) {
                if ((4U & vlSelf->top__DOT__inst)) {
                    if ((2U & vlSelf->top__DOT__inst)) {
                        if ((1U & vlSelf->top__DOT__inst)) {
                            if ((0U == (7U & (vlSelf->top__DOT__inst 
                                              >> 0xcU)))) {
                                vlSelf->top__DOT__imm 
                                    = (((- (IData)(
                                                   (vlSelf->top__DOT__inst 
                                                    >> 0x1fU))) 
                                        << 0xcU) | 
                                       (vlSelf->top__DOT__inst 
                                        >> 0x14U));
                                vlSelf->top__DOT__pc_src = 1U;
                                vlSelf->top__DOT__wb_src = 1U;
                                vlSelf->top__DOT__reg_write_en = 1U;
                                vlSelf->top__DOT__alu_in1 
                                    = vlSelf->rs1_data_debug;
                                vlSelf->top__DOT__alu_in2 
                                    = vlSelf->top__DOT__imm;
                            }
                        }
                    }
                }
            }
        }
    } else if ((0x20U & vlSelf->top__DOT__inst)) {
        if ((0x10U & vlSelf->top__DOT__inst)) {
            if ((1U & (~ (vlSelf->top__DOT__inst >> 3U)))) {
                if ((4U & vlSelf->top__DOT__inst)) {
                    if ((2U & vlSelf->top__DOT__inst)) {
                        if ((1U & vlSelf->top__DOT__inst)) {
                            vlSelf->top__DOT__imm = 
                                (0xfffff000U & vlSelf->top__DOT__inst);
                            vlSelf->top__DOT__reg_write_en = 1U;
                            vlSelf->top__DOT__alu_in1 = 0U;
                            vlSelf->top__DOT__alu_in2 
                                = vlSelf->top__DOT__imm;
                            vlSelf->top__DOT__wb_src = 0U;
                        }
                    }
                } else if ((2U & vlSelf->top__DOT__inst)) {
                    if ((1U & vlSelf->top__DOT__inst)) {
                        if ((IData)((0U == (0xfe007000U 
                                            & vlSelf->top__DOT__inst)))) {
                            vlSelf->top__DOT__reg_write_en = 1U;
                            vlSelf->top__DOT__alu_in1 
                                = vlSelf->rs1_data_debug;
                            vlSelf->top__DOT__alu_in2 
                                = vlSelf->top__DOT__rs2_data;
                            vlSelf->top__DOT__wb_src = 0U;
                        }
                    }
                }
            }
        } else if ((1U & (~ (vlSelf->top__DOT__inst 
                             >> 3U)))) {
            if ((1U & (~ (vlSelf->top__DOT__inst >> 2U)))) {
                if ((2U & vlSelf->top__DOT__inst)) {
                    if ((1U & vlSelf->top__DOT__inst)) {
                        vlSelf->top__DOT__imm = (((- (IData)(
                                                             (vlSelf->top__DOT__inst 
                                                              >> 0x1fU))) 
                                                  << 0xcU) 
                                                 | ((0xfe0U 
                                                     & (vlSelf->top__DOT__inst 
                                                        >> 0x14U)) 
                                                    | (0x1fU 
                                                       & (vlSelf->top__DOT__inst 
                                                          >> 7U))));
                        vlSelf->top__DOT__alu_in1 = vlSelf->rs1_data_debug;
                        vlSelf->top__DOT__alu_in2 = vlSelf->top__DOT__imm;
                        if ((0U == (7U & (vlSelf->top__DOT__inst 
                                          >> 0xcU)))) {
                            vlSelf->top__DOT__mem_we = 1U;
                            vlSelf->top__DOT__mem_type = 2U;
                        } else if ((2U == (7U & (vlSelf->top__DOT__inst 
                                                 >> 0xcU)))) {
                            vlSelf->top__DOT__mem_we = 1U;
                            vlSelf->top__DOT__mem_type = 0U;
                        }
                    }
                }
            }
        }
    } else if ((0x10U & vlSelf->top__DOT__inst)) {
        if ((1U & (~ (vlSelf->top__DOT__inst >> 3U)))) {
            if ((1U & (~ (vlSelf->top__DOT__inst >> 2U)))) {
                if ((2U & vlSelf->top__DOT__inst)) {
                    if ((1U & vlSelf->top__DOT__inst)) {
                        if ((0U == (7U & (vlSelf->top__DOT__inst 
                                          >> 0xcU)))) {
                            vlSelf->top__DOT__imm = 
                                (((- (IData)((vlSelf->top__DOT__inst 
                                              >> 0x1fU))) 
                                  << 0xcU) | (vlSelf->top__DOT__inst 
                                              >> 0x14U));
                            vlSelf->top__DOT__reg_write_en = 1U;
                            vlSelf->top__DOT__alu_in1 
                                = vlSelf->rs1_data_debug;
                            vlSelf->top__DOT__alu_in2 
                                = vlSelf->top__DOT__imm;
                            vlSelf->top__DOT__wb_src = 0U;
                        }
                    }
                }
            }
        }
    } else if ((1U & (~ (vlSelf->top__DOT__inst >> 3U)))) {
        if ((1U & (~ (vlSelf->top__DOT__inst >> 2U)))) {
            if ((2U & vlSelf->top__DOT__inst)) {
                if ((1U & vlSelf->top__DOT__inst)) {
                    vlSelf->top__DOT__imm = (((- (IData)(
                                                         (vlSelf->top__DOT__inst 
                                                          >> 0x1fU))) 
                                              << 0xcU) 
                                             | (vlSelf->top__DOT__inst 
                                                >> 0x14U));
                    vlSelf->top__DOT__alu_in1 = vlSelf->rs1_data_debug;
                    vlSelf->top__DOT__alu_in2 = vlSelf->top__DOT__imm;
                    if ((2U == (7U & (vlSelf->top__DOT__inst 
                                      >> 0xcU)))) {
                        vlSelf->top__DOT__reg_write_en = 1U;
                        vlSelf->top__DOT__mem_re = 1U;
                        vlSelf->top__DOT__mem_type = 0U;
                        vlSelf->top__DOT__wb_src = 2U;
                    } else if ((4U == (7U & (vlSelf->top__DOT__inst 
                                             >> 0xcU)))) {
                        vlSelf->top__DOT__reg_write_en = 1U;
                        vlSelf->top__DOT__mem_re = 1U;
                        vlSelf->top__DOT__mem_type = 2U;
                        vlSelf->top__DOT__wb_src = 2U;
                    }
                }
            }
        }
    }
    vlSelf->top__DOT__wdata = ((IData)(vlSelf->top__DOT__mem_we)
                                ? ((0U == (IData)(vlSelf->top__DOT__mem_type))
                                    ? vlSelf->top__DOT__rs2_data
                                    : ((1U == (IData)(vlSelf->top__DOT__mem_type))
                                        ? ((vlSelf->top__DOT__rs2_data 
                                            << 0x10U) 
                                           | (0xffffU 
                                              & vlSelf->top__DOT__rs2_data))
                                        : ((2U == (IData)(vlSelf->top__DOT__mem_type))
                                            ? ((vlSelf->top__DOT__rs2_data 
                                                << 0x18U) 
                                               | ((0xff0000U 
                                                   & (vlSelf->top__DOT__rs2_data 
                                                      << 0x10U)) 
                                                  | ((0xff00U 
                                                      & (vlSelf->top__DOT__rs2_data 
                                                         << 8U)) 
                                                     | (0xffU 
                                                        & vlSelf->top__DOT__rs2_data))))
                                            : 0U)))
                                : 0U);
    if (vlSelf->top__DOT__pc_src) {
        vlSelf->pc_src_debug = 1U;
        vlSelf->top__DOT__next_pc = (0xfffffffeU & 
                                     (vlSelf->top__DOT__imm 
                                      + vlSelf->rs1_data_debug));
    } else {
        vlSelf->pc_src_debug = 0U;
        vlSelf->top__DOT__next_pc = ((IData)(4U) + vlSelf->top__DOT__pc_reg);
    }
    vlSelf->top__DOT__alu_res = (vlSelf->top__DOT__alu_in1 
                                 + vlSelf->top__DOT__alu_in2);
    Vtop___024unit____Vdpiimwrap_pmem_read_TOP____024unit(vlSelf->top__DOT__alu_res, vlSelf->__Vfunc_pmem_read__1__Vfuncout);
    vlSelf->top__DOT__raw_rdata = ((IData)(vlSelf->top__DOT__mem_re)
                                    ? vlSelf->__Vfunc_pmem_read__1__Vfuncout
                                    : 0U);
}
