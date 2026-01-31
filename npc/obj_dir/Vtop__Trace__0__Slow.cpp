// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals
#include "verilated_vcd_c.h"
#include "Vtop__Syms.h"


VL_ATTR_COLD void Vtop___024root__trace_init_sub__TOP__0(Vtop___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root__trace_init_sub__TOP__0\n"); );
    // Init
    const int c = vlSymsp->__Vm_baseCode;
    // Body
    tracep->declBit(c+90,"clk", false,-1);
    tracep->declBit(c+91,"rst", false,-1);
    tracep->declBus(c+92,"pc", false,-1, 31,0);
    tracep->declBit(c+93,"pc_src_debug", false,-1);
    tracep->declBus(c+94,"rs1_data_debug", false,-1, 31,0);
    tracep->declBus(c+95,"a0_debug", false,-1, 31,0);
    for (int i = 0; i < 32; ++i) {
        tracep->declBus(c+96+i*1,"rf_debug", true,(i+0), 31,0);
    }
    tracep->pushNamePrefix("top ");
    tracep->declBit(c+90,"clk", false,-1);
    tracep->declBit(c+91,"rst", false,-1);
    tracep->declBus(c+92,"pc", false,-1, 31,0);
    tracep->declBit(c+93,"pc_src_debug", false,-1);
    tracep->declBus(c+94,"rs1_data_debug", false,-1, 31,0);
    tracep->declBus(c+95,"a0_debug", false,-1, 31,0);
    for (int i = 0; i < 32; ++i) {
        tracep->declBus(c+96+i*1,"rf_debug", true,(i+0), 31,0);
    }
    tracep->declBus(c+1,"pc_reg", false,-1, 31,0);
    tracep->declBus(c+2,"rs1_addr", false,-1, 4,0);
    tracep->declBus(c+3,"rs2_addr", false,-1, 4,0);
    tracep->declBus(c+4,"rd_addr", false,-1, 4,0);
    tracep->declBus(c+94,"rs1_data", false,-1, 31,0);
    tracep->declBus(c+5,"rs2_data", false,-1, 31,0);
    tracep->declBus(c+6,"imm", false,-1, 31,0);
    tracep->declBus(c+7,"alu_in1", false,-1, 31,0);
    tracep->declBus(c+8,"alu_in2", false,-1, 31,0);
    tracep->declBus(c+9,"alu_res", false,-1, 31,0);
    tracep->declBit(c+10,"reg_write_en", false,-1);
    tracep->declBit(c+11,"pc_src", false,-1);
    tracep->declBus(c+12,"wb_src", false,-1, 1,0);
    tracep->declBit(c+13,"mem_we", false,-1);
    tracep->declBus(c+14,"mem_type", false,-1, 2,0);
    tracep->declBit(c+15,"mem_re", false,-1);
    tracep->declBus(c+16,"pc_plus4", false,-1, 31,0);
    tracep->declBus(c+128,"jalr_target", false,-1, 31,0);
    tracep->declBus(c+129,"next_pc", false,-1, 31,0);
    tracep->declBus(c+17,"inst", false,-1, 31,0);
    tracep->declBus(c+18,"raw_rdata", false,-1, 31,0);
    tracep->declBus(c+19,"mem_rdata", false,-1, 31,0);
    tracep->declBus(c+20,"wmask", false,-1, 3,0);
    tracep->declBus(c+21,"wdata", false,-1, 31,0);
    tracep->declBus(c+22,"final_wb_data", false,-1, 31,0);
    tracep->pushNamePrefix("my_idu ");
    tracep->declBus(c+17,"inst", false,-1, 31,0);
    tracep->declBus(c+94,"rs1_data", false,-1, 31,0);
    tracep->declBus(c+5,"rs2_data", false,-1, 31,0);
    tracep->declBus(c+2,"rs1_addr", false,-1, 4,0);
    tracep->declBus(c+3,"rs2_addr", false,-1, 4,0);
    tracep->declBus(c+4,"rd_addr", false,-1, 4,0);
    tracep->declBus(c+6,"imm", false,-1, 31,0);
    tracep->declBit(c+10,"reg_write_en", false,-1);
    tracep->declBus(c+7,"alu_in1", false,-1, 31,0);
    tracep->declBus(c+8,"alu_in2", false,-1, 31,0);
    tracep->declBit(c+11,"pc_src", false,-1);
    tracep->declBus(c+12,"wb_src", false,-1, 1,0);
    tracep->declBit(c+13,"mem_write_en", false,-1);
    tracep->declBit(c+15,"mem_read_en", false,-1);
    tracep->declBus(c+14,"mem_type", false,-1, 2,0);
    tracep->declBus(c+23,"opcode", false,-1, 6,0);
    tracep->declBus(c+24,"funct7", false,-1, 6,0);
    tracep->declBus(c+25,"funct3", false,-1, 2,0);
    tracep->popNamePrefix(1);
    tracep->pushNamePrefix("my_rf ");
    tracep->declBit(c+90,"clk", false,-1);
    tracep->declBus(c+22,"wdata", false,-1, 31,0);
    tracep->declBus(c+4,"waddr", false,-1, 4,0);
    tracep->declBit(c+10,"wen", false,-1);
    tracep->declBus(c+2,"raddr1", false,-1, 4,0);
    tracep->declBus(c+3,"raddr2", false,-1, 4,0);
    tracep->declBus(c+94,"rdata1", false,-1, 31,0);
    tracep->declBus(c+5,"rdata2", false,-1, 31,0);
    for (int i = 0; i < 32; ++i) {
        tracep->declBus(c+26+i*1,"rf_debug", true,(i+0), 31,0);
    }
    for (int i = 0; i < 32; ++i) {
        tracep->declBus(c+58+i*1,"rf", true,(i+0), 31,0);
    }
    tracep->popNamePrefix(2);
}

VL_ATTR_COLD void Vtop___024root__trace_init_top(Vtop___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root__trace_init_top\n"); );
    // Body
    Vtop___024root__trace_init_sub__TOP__0(vlSelf, tracep);
}

VL_ATTR_COLD void Vtop___024root__trace_full_top_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtop___024root__trace_chg_top_0(void* voidSelf, VerilatedVcd::Buffer* bufp);
void Vtop___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/);

VL_ATTR_COLD void Vtop___024root__trace_register(Vtop___024root* vlSelf, VerilatedVcd* tracep) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root__trace_register\n"); );
    // Body
    tracep->addFullCb(&Vtop___024root__trace_full_top_0, vlSelf);
    tracep->addChgCb(&Vtop___024root__trace_chg_top_0, vlSelf);
    tracep->addCleanupCb(&Vtop___024root__trace_cleanup, vlSelf);
}

VL_ATTR_COLD void Vtop___024root__trace_full_sub_0(Vtop___024root* vlSelf, VerilatedVcd::Buffer* bufp);

VL_ATTR_COLD void Vtop___024root__trace_full_top_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root__trace_full_top_0\n"); );
    // Init
    Vtop___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtop___024root*>(voidSelf);
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    // Body
    Vtop___024root__trace_full_sub_0((&vlSymsp->TOP), bufp);
}

VL_ATTR_COLD void Vtop___024root__trace_full_sub_0(Vtop___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    if (false && vlSelf) {}  // Prevent unused
    Vtop__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop___024root__trace_full_sub_0\n"); );
    // Init
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode);
    // Body
    bufp->fullIData(oldp+1,(vlSelf->top__DOT__pc_reg),32);
    bufp->fullCData(oldp+2,((0x1fU & (vlSelf->top__DOT__inst 
                                      >> 0xfU))),5);
    bufp->fullCData(oldp+3,((0x1fU & (vlSelf->top__DOT__inst 
                                      >> 0x14U))),5);
    bufp->fullCData(oldp+4,((0x1fU & (vlSelf->top__DOT__inst 
                                      >> 7U))),5);
    bufp->fullIData(oldp+5,(vlSelf->top__DOT__rs2_data),32);
    bufp->fullIData(oldp+6,(vlSelf->top__DOT__imm),32);
    bufp->fullIData(oldp+7,(vlSelf->top__DOT__alu_in1),32);
    bufp->fullIData(oldp+8,(vlSelf->top__DOT__alu_in2),32);
    bufp->fullIData(oldp+9,(vlSelf->top__DOT__alu_res),32);
    bufp->fullBit(oldp+10,(vlSelf->top__DOT__reg_write_en));
    bufp->fullBit(oldp+11,(vlSelf->top__DOT__pc_src));
    bufp->fullCData(oldp+12,(vlSelf->top__DOT__wb_src),2);
    bufp->fullBit(oldp+13,(vlSelf->top__DOT__mem_we));
    bufp->fullCData(oldp+14,(vlSelf->top__DOT__mem_type),3);
    bufp->fullBit(oldp+15,(vlSelf->top__DOT__mem_re));
    bufp->fullIData(oldp+16,(((IData)(4U) + vlSelf->top__DOT__pc_reg)),32);
    bufp->fullIData(oldp+17,(vlSelf->top__DOT__inst),32);
    bufp->fullIData(oldp+18,(vlSelf->top__DOT__raw_rdata),32);
    bufp->fullIData(oldp+19,(((0U == (IData)(vlSelf->top__DOT__mem_type))
                               ? vlSelf->top__DOT__raw_rdata
                               : ((1U == (IData)(vlSelf->top__DOT__mem_type))
                                   ? ((0U == (3U & vlSelf->top__DOT__alu_res))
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
                                           ? ((1U & vlSelf->top__DOT__alu_res)
                                               ? (vlSelf->top__DOT__raw_rdata 
                                                  >> 0x18U)
                                               : (0xffU 
                                                  & (vlSelf->top__DOT__raw_rdata 
                                                     >> 0x10U)))
                                           : ((1U & vlSelf->top__DOT__alu_res)
                                               ? (0xffU 
                                                  & (vlSelf->top__DOT__raw_rdata 
                                                     >> 8U))
                                               : (0xffU 
                                                  & vlSelf->top__DOT__raw_rdata)))
                                       : 0U)))),32);
    bufp->fullCData(oldp+20,(((IData)(vlSelf->top__DOT__mem_we)
                               ? ((0U == (IData)(vlSelf->top__DOT__mem_type))
                                   ? 0xfU : (0xfU & 
                                             ((1U == (IData)(vlSelf->top__DOT__mem_type))
                                               ? ((IData)(3U) 
                                                  << 
                                                  (3U 
                                                   & vlSelf->top__DOT__alu_res))
                                               : ((2U 
                                                   == (IData)(vlSelf->top__DOT__mem_type))
                                                   ? 
                                                  ((IData)(1U) 
                                                   << 
                                                   (3U 
                                                    & vlSelf->top__DOT__alu_res))
                                                   : 0U))))
                               : 0U)),4);
    bufp->fullIData(oldp+21,(vlSelf->top__DOT__wdata),32);
    bufp->fullIData(oldp+22,(((0U == (IData)(vlSelf->top__DOT__wb_src))
                               ? vlSelf->top__DOT__alu_res
                               : ((1U == (IData)(vlSelf->top__DOT__wb_src))
                                   ? ((IData)(4U) + vlSelf->top__DOT__pc_reg)
                                   : ((2U == (IData)(vlSelf->top__DOT__wb_src))
                                       ? ((0U == (IData)(vlSelf->top__DOT__mem_type))
                                           ? vlSelf->top__DOT__raw_rdata
                                           : ((1U == (IData)(vlSelf->top__DOT__mem_type))
                                               ? ((0U 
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
                                               : ((2U 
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
    bufp->fullCData(oldp+23,((0x7fU & vlSelf->top__DOT__inst)),7);
    bufp->fullCData(oldp+24,((vlSelf->top__DOT__inst 
                              >> 0x19U)),7);
    bufp->fullCData(oldp+25,((7U & (vlSelf->top__DOT__inst 
                                    >> 0xcU))),3);
    bufp->fullIData(oldp+26,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[0]),32);
    bufp->fullIData(oldp+27,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[1]),32);
    bufp->fullIData(oldp+28,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[2]),32);
    bufp->fullIData(oldp+29,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[3]),32);
    bufp->fullIData(oldp+30,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[4]),32);
    bufp->fullIData(oldp+31,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[5]),32);
    bufp->fullIData(oldp+32,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[6]),32);
    bufp->fullIData(oldp+33,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[7]),32);
    bufp->fullIData(oldp+34,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[8]),32);
    bufp->fullIData(oldp+35,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[9]),32);
    bufp->fullIData(oldp+36,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[10]),32);
    bufp->fullIData(oldp+37,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[11]),32);
    bufp->fullIData(oldp+38,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[12]),32);
    bufp->fullIData(oldp+39,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[13]),32);
    bufp->fullIData(oldp+40,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[14]),32);
    bufp->fullIData(oldp+41,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[15]),32);
    bufp->fullIData(oldp+42,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[16]),32);
    bufp->fullIData(oldp+43,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[17]),32);
    bufp->fullIData(oldp+44,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[18]),32);
    bufp->fullIData(oldp+45,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[19]),32);
    bufp->fullIData(oldp+46,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[20]),32);
    bufp->fullIData(oldp+47,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[21]),32);
    bufp->fullIData(oldp+48,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[22]),32);
    bufp->fullIData(oldp+49,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[23]),32);
    bufp->fullIData(oldp+50,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[24]),32);
    bufp->fullIData(oldp+51,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[25]),32);
    bufp->fullIData(oldp+52,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[26]),32);
    bufp->fullIData(oldp+53,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[27]),32);
    bufp->fullIData(oldp+54,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[28]),32);
    bufp->fullIData(oldp+55,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[29]),32);
    bufp->fullIData(oldp+56,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[30]),32);
    bufp->fullIData(oldp+57,(vlSelf->top__DOT____Vcellout__my_rf__rf_debug[31]),32);
    bufp->fullIData(oldp+58,(vlSelf->top__DOT__my_rf__DOT__rf[0]),32);
    bufp->fullIData(oldp+59,(vlSelf->top__DOT__my_rf__DOT__rf[1]),32);
    bufp->fullIData(oldp+60,(vlSelf->top__DOT__my_rf__DOT__rf[2]),32);
    bufp->fullIData(oldp+61,(vlSelf->top__DOT__my_rf__DOT__rf[3]),32);
    bufp->fullIData(oldp+62,(vlSelf->top__DOT__my_rf__DOT__rf[4]),32);
    bufp->fullIData(oldp+63,(vlSelf->top__DOT__my_rf__DOT__rf[5]),32);
    bufp->fullIData(oldp+64,(vlSelf->top__DOT__my_rf__DOT__rf[6]),32);
    bufp->fullIData(oldp+65,(vlSelf->top__DOT__my_rf__DOT__rf[7]),32);
    bufp->fullIData(oldp+66,(vlSelf->top__DOT__my_rf__DOT__rf[8]),32);
    bufp->fullIData(oldp+67,(vlSelf->top__DOT__my_rf__DOT__rf[9]),32);
    bufp->fullIData(oldp+68,(vlSelf->top__DOT__my_rf__DOT__rf[10]),32);
    bufp->fullIData(oldp+69,(vlSelf->top__DOT__my_rf__DOT__rf[11]),32);
    bufp->fullIData(oldp+70,(vlSelf->top__DOT__my_rf__DOT__rf[12]),32);
    bufp->fullIData(oldp+71,(vlSelf->top__DOT__my_rf__DOT__rf[13]),32);
    bufp->fullIData(oldp+72,(vlSelf->top__DOT__my_rf__DOT__rf[14]),32);
    bufp->fullIData(oldp+73,(vlSelf->top__DOT__my_rf__DOT__rf[15]),32);
    bufp->fullIData(oldp+74,(vlSelf->top__DOT__my_rf__DOT__rf[16]),32);
    bufp->fullIData(oldp+75,(vlSelf->top__DOT__my_rf__DOT__rf[17]),32);
    bufp->fullIData(oldp+76,(vlSelf->top__DOT__my_rf__DOT__rf[18]),32);
    bufp->fullIData(oldp+77,(vlSelf->top__DOT__my_rf__DOT__rf[19]),32);
    bufp->fullIData(oldp+78,(vlSelf->top__DOT__my_rf__DOT__rf[20]),32);
    bufp->fullIData(oldp+79,(vlSelf->top__DOT__my_rf__DOT__rf[21]),32);
    bufp->fullIData(oldp+80,(vlSelf->top__DOT__my_rf__DOT__rf[22]),32);
    bufp->fullIData(oldp+81,(vlSelf->top__DOT__my_rf__DOT__rf[23]),32);
    bufp->fullIData(oldp+82,(vlSelf->top__DOT__my_rf__DOT__rf[24]),32);
    bufp->fullIData(oldp+83,(vlSelf->top__DOT__my_rf__DOT__rf[25]),32);
    bufp->fullIData(oldp+84,(vlSelf->top__DOT__my_rf__DOT__rf[26]),32);
    bufp->fullIData(oldp+85,(vlSelf->top__DOT__my_rf__DOT__rf[27]),32);
    bufp->fullIData(oldp+86,(vlSelf->top__DOT__my_rf__DOT__rf[28]),32);
    bufp->fullIData(oldp+87,(vlSelf->top__DOT__my_rf__DOT__rf[29]),32);
    bufp->fullIData(oldp+88,(vlSelf->top__DOT__my_rf__DOT__rf[30]),32);
    bufp->fullIData(oldp+89,(vlSelf->top__DOT__my_rf__DOT__rf[31]),32);
    bufp->fullBit(oldp+90,(vlSelf->clk));
    bufp->fullBit(oldp+91,(vlSelf->rst));
    bufp->fullIData(oldp+92,(vlSelf->pc),32);
    bufp->fullBit(oldp+93,(vlSelf->pc_src_debug));
    bufp->fullIData(oldp+94,(vlSelf->rs1_data_debug),32);
    bufp->fullIData(oldp+95,(vlSelf->a0_debug),32);
    bufp->fullIData(oldp+96,(vlSelf->rf_debug[0]),32);
    bufp->fullIData(oldp+97,(vlSelf->rf_debug[1]),32);
    bufp->fullIData(oldp+98,(vlSelf->rf_debug[2]),32);
    bufp->fullIData(oldp+99,(vlSelf->rf_debug[3]),32);
    bufp->fullIData(oldp+100,(vlSelf->rf_debug[4]),32);
    bufp->fullIData(oldp+101,(vlSelf->rf_debug[5]),32);
    bufp->fullIData(oldp+102,(vlSelf->rf_debug[6]),32);
    bufp->fullIData(oldp+103,(vlSelf->rf_debug[7]),32);
    bufp->fullIData(oldp+104,(vlSelf->rf_debug[8]),32);
    bufp->fullIData(oldp+105,(vlSelf->rf_debug[9]),32);
    bufp->fullIData(oldp+106,(vlSelf->rf_debug[10]),32);
    bufp->fullIData(oldp+107,(vlSelf->rf_debug[11]),32);
    bufp->fullIData(oldp+108,(vlSelf->rf_debug[12]),32);
    bufp->fullIData(oldp+109,(vlSelf->rf_debug[13]),32);
    bufp->fullIData(oldp+110,(vlSelf->rf_debug[14]),32);
    bufp->fullIData(oldp+111,(vlSelf->rf_debug[15]),32);
    bufp->fullIData(oldp+112,(vlSelf->rf_debug[16]),32);
    bufp->fullIData(oldp+113,(vlSelf->rf_debug[17]),32);
    bufp->fullIData(oldp+114,(vlSelf->rf_debug[18]),32);
    bufp->fullIData(oldp+115,(vlSelf->rf_debug[19]),32);
    bufp->fullIData(oldp+116,(vlSelf->rf_debug[20]),32);
    bufp->fullIData(oldp+117,(vlSelf->rf_debug[21]),32);
    bufp->fullIData(oldp+118,(vlSelf->rf_debug[22]),32);
    bufp->fullIData(oldp+119,(vlSelf->rf_debug[23]),32);
    bufp->fullIData(oldp+120,(vlSelf->rf_debug[24]),32);
    bufp->fullIData(oldp+121,(vlSelf->rf_debug[25]),32);
    bufp->fullIData(oldp+122,(vlSelf->rf_debug[26]),32);
    bufp->fullIData(oldp+123,(vlSelf->rf_debug[27]),32);
    bufp->fullIData(oldp+124,(vlSelf->rf_debug[28]),32);
    bufp->fullIData(oldp+125,(vlSelf->rf_debug[29]),32);
    bufp->fullIData(oldp+126,(vlSelf->rf_debug[30]),32);
    bufp->fullIData(oldp+127,(vlSelf->rf_debug[31]),32);
    bufp->fullIData(oldp+128,((0xfffffffeU & (vlSelf->top__DOT__imm 
                                              + vlSelf->rs1_data_debug))),32);
    bufp->fullIData(oldp+129,(((IData)(vlSelf->top__DOT__pc_src)
                                ? (0xfffffffeU & (vlSelf->top__DOT__imm 
                                                  + vlSelf->rs1_data_debug))
                                : ((IData)(4U) + vlSelf->top__DOT__pc_reg))),32);
}
