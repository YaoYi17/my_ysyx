// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_vcd_c.h"
#include "Vtop__Syms.h"


void Vtop___024root__trace_chg_sub_0(Vtop___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtop___024root__trace_chg_top_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root__trace_chg_top_0\n"); );
    // Init
    Vtop___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtop___024root*>(voidSelf);
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    // Body
    Vtop___024root__trace_chg_sub_0((&vlSymsp->TOP), bufp);
}

void Vtop___024root__trace_chg_sub_0(Vtop___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root__trace_chg_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 1);
    // Body
    if (VL_UNLIKELY(vlSelf->__Vm_traceActivity[1U])) {
        bufp->chgIData(oldp+0,(vlSelf->top__DOT__pc_reg),32);
        bufp->chgCData(oldp+1,((0x1fU & (vlSelf->top__DOT__inst 
                                         >> 0xfU))),5);
        bufp->chgCData(oldp+2,((0x1fU & (vlSelf->top__DOT__inst 
                                         >> 0x14U))),5);
        bufp->chgCData(oldp+3,((0x1fU & (vlSelf->top__DOT__inst 
                                         >> 7U))),5);
        bufp->chgIData(oldp+4,(vlSelf->top__DOT__rs2_data),32);
        bufp->chgIData(oldp+5,(vlSelf->top__DOT__imm),32);
        bufp->chgIData(oldp+6,(vlSelf->top__DOT__alu_in1),32);
        bufp->chgIData(oldp+7,(vlSelf->top__DOT__alu_in2),32);
        bufp->chgIData(oldp+8,(vlSelf->top__DOT__alu_res),32);
        bufp->chgCData(oldp+9,(vlSelf->top__DOT__alu_op),4);
        bufp->chgBit(oldp+10,(vlSelf->top__DOT__reg_write_en));
        bufp->chgBit(oldp+11,(vlSelf->top__DOT__pc_src));
        bufp->chgCData(oldp+12,(vlSelf->top__DOT__wb_src),2);
        bufp->chgBit(oldp+13,(vlSelf->top__DOT__mem_we));
        bufp->chgCData(oldp+14,(vlSelf->top__DOT__mem_type),3);
        bufp->chgBit(oldp+15,(vlSelf->top__DOT__mem_re));
        bufp->chgIData(oldp+16,(((IData)(4U) + vlSelf->top__DOT__pc_reg)),32);
        bufp->chgIData(oldp+17,(vlSelf->top__DOT__inst),32);
        bufp->chgIData(oldp+18,(vlSelf->top__DOT__raw_rdata),32);
        bufp->chgIData(oldp+19,(((0U == (IData)(vlSelf->top__DOT__mem_type))
                                  ? vlSelf->top__DOT__raw_rdata
                                  : ((1U == (IData)(vlSelf->top__DOT__mem_type))
                                      ? ((0U == (3U 
                                                 & vlSelf->top__DOT__alu_res))
                                          ? (((- (IData)(
                                                         (1U 
                                                          & (vlSelf->top__DOT__raw_rdata 
                                                             >> 0xfU)))) 
                                              << 0x10U) 
                                             | (0xffffU 
                                                & vlSelf->top__DOT__raw_rdata))
                                          : (((- (IData)(
                                                         (vlSelf->top__DOT__raw_rdata 
                                                          >> 0x1fU))) 
                                              << 0x10U) 
                                             | (vlSelf->top__DOT__raw_rdata 
                                                >> 0x10U)))
                                      : ((2U == (IData)(vlSelf->top__DOT__mem_type))
                                          ? ((2U & vlSelf->top__DOT__alu_res)
                                              ? ((1U 
                                                  & vlSelf->top__DOT__alu_res)
                                                  ? 
                                                 (vlSelf->top__DOT__raw_rdata 
                                                  >> 0x18U)
                                                  : 
                                                 (0xffU 
                                                  & (vlSelf->top__DOT__raw_rdata 
                                                     >> 0x10U)))
                                              : ((1U 
                                                  & vlSelf->top__DOT__alu_res)
                                                  ? 
                                                 (0xffU 
                                                  & (vlSelf->top__DOT__raw_rdata 
                                                     >> 8U))
                                                  : 
                                                 (0xffU 
                                                  & vlSelf->top__DOT__raw_rdata)))
                                          : 0U)))),32);
        bufp->chgCData(oldp+20,(((IData)(vlSelf->top__DOT__mem_we)
                                  ? ((0U == (IData)(vlSelf->top__DOT__mem_type))
                                      ? 0xfU : (0xfU 
                                                & ((1U 
                                                    == (IData)(vlSelf->top__DOT__mem_type))
                                                    ? 
                                                   ((IData)(3U) 
                                                    << 
                                                    (3U 
                                                     & vlSelf->top__DOT__alu_res))
                                                    : 
                                                   ((2U 
                                                     == (IData)(vlSelf->top__DOT__mem_type))
                                                     ? 
                                                    ((IData)(1U) 
                                                     << 
                                                     (3U 
                                                      & vlSelf->top__DOT__alu_res))
                                                     : 0U))))
                                  : 0U)),4);
        bufp->chgIData(oldp+21,(vlSelf->top__DOT__wdata),32);
        bufp->chgIData(oldp+22,(((0U == (IData)(vlSelf->top__DOT__wb_src))
                                  ? vlSelf->top__DOT__alu_res
                                  : ((1U == (IData)(vlSelf->top__DOT__wb_src))
                                      ? ((IData)(4U) 
                                         + vlSelf->top__DOT__pc_reg)
                                      : ((2U == (IData)(vlSelf->top__DOT__wb_src))
                                          ? ((0U == (IData)(vlSelf->top__DOT__mem_type))
                                              ? vlSelf->top__DOT__raw_rdata
                                              : ((1U 
                                                  == (IData)(vlSelf->top__DOT__mem_type))
                                                  ? 
                                                 ((0U 
                                                   == 
                                                   (3U 
                                                    & vlSelf->top__DOT__alu_res))
                                                   ? 
                                                  (((- (IData)(
                                                               (1U 
                                                                & (vlSelf->top__DOT__raw_rdata 
                                                                   >> 0xfU)))) 
                                                    << 0x10U) 
                                                   | (0xffffU 
                                                      & vlSelf->top__DOT__raw_rdata))
                                                   : 
                                                  (((- (IData)(
                                                               (vlSelf->top__DOT__raw_rdata 
                                                                >> 0x1fU))) 
                                                    << 0x10U) 
                                                   | (vlSelf->top__DOT__raw_rdata 
                                                      >> 0x10U)))
                                                  : 
                                                 ((2U 
                                                   == (IData)(vlSelf->top__DOT__mem_type))
                                                   ? 
                                                  ((2U 
                                                    & vlSelf->top__DOT__alu_res)
                                                    ? 
                                                   ((1U 
                                                     & vlSelf->top__DOT__alu_res)
                                                     ? 
                                                    (vlSelf->top__DOT__raw_rdata 
                                                     >> 0x18U)
                                                     : 
                                                    (0xffU 
                                                     & (vlSelf->top__DOT__raw_rdata 
                                                        >> 0x10U)))
                                                    : 
                                                   ((1U 
                                                     & vlSelf->top__DOT__alu_res)
                                                     ? 
                                                    (0xffU 
                                                     & (vlSelf->top__DOT__raw_rdata 
                                                        >> 8U))
                                                     : 
                                                    (0xffU 
                                                     & vlSelf->top__DOT__raw_rdata)))
                                                   : 0U)))
                                          : vlSelf->top__DOT__alu_res)))),32);
        bufp->chgCData(oldp+23,((0x7fU & vlSelf->top__DOT__inst)),7);
        bufp->chgCData(oldp+24,((vlSelf->top__DOT__inst 
                                 >> 0x19U)),7);
        bufp->chgCData(oldp+25,((7U & (vlSelf->top__DOT__inst 
                                       >> 0xcU))),3);
        bufp->chgIData(oldp+26,(vlSelf->top__DOT__my_rf__DOT__rf[0]),32);
        bufp->chgIData(oldp+27,(vlSelf->top__DOT__my_rf__DOT__rf[1]),32);
        bufp->chgIData(oldp+28,(vlSelf->top__DOT__my_rf__DOT__rf[2]),32);
        bufp->chgIData(oldp+29,(vlSelf->top__DOT__my_rf__DOT__rf[3]),32);
        bufp->chgIData(oldp+30,(vlSelf->top__DOT__my_rf__DOT__rf[4]),32);
        bufp->chgIData(oldp+31,(vlSelf->top__DOT__my_rf__DOT__rf[5]),32);
        bufp->chgIData(oldp+32,(vlSelf->top__DOT__my_rf__DOT__rf[6]),32);
        bufp->chgIData(oldp+33,(vlSelf->top__DOT__my_rf__DOT__rf[7]),32);
        bufp->chgIData(oldp+34,(vlSelf->top__DOT__my_rf__DOT__rf[8]),32);
        bufp->chgIData(oldp+35,(vlSelf->top__DOT__my_rf__DOT__rf[9]),32);
        bufp->chgIData(oldp+36,(vlSelf->top__DOT__my_rf__DOT__rf[10]),32);
        bufp->chgIData(oldp+37,(vlSelf->top__DOT__my_rf__DOT__rf[11]),32);
        bufp->chgIData(oldp+38,(vlSelf->top__DOT__my_rf__DOT__rf[12]),32);
        bufp->chgIData(oldp+39,(vlSelf->top__DOT__my_rf__DOT__rf[13]),32);
        bufp->chgIData(oldp+40,(vlSelf->top__DOT__my_rf__DOT__rf[14]),32);
        bufp->chgIData(oldp+41,(vlSelf->top__DOT__my_rf__DOT__rf[15]),32);
        bufp->chgIData(oldp+42,(vlSelf->top__DOT__my_rf__DOT__rf[16]),32);
        bufp->chgIData(oldp+43,(vlSelf->top__DOT__my_rf__DOT__rf[17]),32);
        bufp->chgIData(oldp+44,(vlSelf->top__DOT__my_rf__DOT__rf[18]),32);
        bufp->chgIData(oldp+45,(vlSelf->top__DOT__my_rf__DOT__rf[19]),32);
        bufp->chgIData(oldp+46,(vlSelf->top__DOT__my_rf__DOT__rf[20]),32);
        bufp->chgIData(oldp+47,(vlSelf->top__DOT__my_rf__DOT__rf[21]),32);
        bufp->chgIData(oldp+48,(vlSelf->top__DOT__my_rf__DOT__rf[22]),32);
        bufp->chgIData(oldp+49,(vlSelf->top__DOT__my_rf__DOT__rf[23]),32);
        bufp->chgIData(oldp+50,(vlSelf->top__DOT__my_rf__DOT__rf[24]),32);
        bufp->chgIData(oldp+51,(vlSelf->top__DOT__my_rf__DOT__rf[25]),32);
        bufp->chgIData(oldp+52,(vlSelf->top__DOT__my_rf__DOT__rf[26]),32);
        bufp->chgIData(oldp+53,(vlSelf->top__DOT__my_rf__DOT__rf[27]),32);
        bufp->chgIData(oldp+54,(vlSelf->top__DOT__my_rf__DOT__rf[28]),32);
        bufp->chgIData(oldp+55,(vlSelf->top__DOT__my_rf__DOT__rf[29]),32);
        bufp->chgIData(oldp+56,(vlSelf->top__DOT__my_rf__DOT__rf[30]),32);
        bufp->chgIData(oldp+57,(vlSelf->top__DOT__my_rf__DOT__rf[31]),32);
    }
    bufp->chgBit(oldp+58,(vlSelf->clk));
    bufp->chgBit(oldp+59,(vlSelf->rst));
    bufp->chgIData(oldp+60,(vlSelf->pc),32);
    bufp->chgBit(oldp+61,(vlSelf->pc_src_debug));
    bufp->chgIData(oldp+62,(vlSelf->rs1_data_debug),32);
    bufp->chgIData(oldp+63,(vlSelf->a0_debug),32);
    bufp->chgIData(oldp+64,((0xfffffffeU & (vlSelf->top__DOT__imm 
                                            + vlSelf->rs1_data_debug))),32);
    bufp->chgIData(oldp+65,(((IData)(vlSelf->top__DOT__pc_src)
                              ? (0xfffffffeU & (vlSelf->top__DOT__imm 
                                                + vlSelf->rs1_data_debug))
                              : ((IData)(4U) + vlSelf->top__DOT__pc_reg))),32);
}

void Vtop___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root__trace_cleanup\n"); );
    // Init
    Vtop___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtop___024root*>(voidSelf);
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
}
