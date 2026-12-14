// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design internal header
// See Vnpc_sim_top.h for the primary calling header

#ifndef VERILATED_VNPC_SIM_TOP___024ROOT_H_
#define VERILATED_VNPC_SIM_TOP___024ROOT_H_  // guard

#include "verilated.h"
class Vnpc_sim_top___024unit;


class Vnpc_sim_top__Syms;

class alignas(VL_CACHE_LINE_BYTES) Vnpc_sim_top___024root final {
  public:
    // CELLS
    Vnpc_sim_top___024unit* __PVT____024unit;

    // DESIGN SPECIFIC STATE
    // Anonymous structures to workaround compiler member-count bugs
    struct {
        VL_IN8(clock,0,0);
        VL_IN8(reset,0,0);
        CData/*0:0*/ npc_sim_top__DOT__r_busy;
        CData/*7:0*/ npc_sim_top__DOT__r_len_q;
        CData/*7:0*/ npc_sim_top__DOT__r_beat_q;
        CData/*3:0*/ npc_sim_top__DOT__r_id_q;
        CData/*0:0*/ npc_sim_top__DOT__w_resp_busy;
        CData/*0:0*/ npc_sim_top__DOT__aw_seen;
        CData/*0:0*/ npc_sim_top__DOT__w_seen;
        CData/*3:0*/ npc_sim_top__DOT__aw_id_q;
        CData/*3:0*/ npc_sim_top__DOT__w_strb_q;
        CData/*0:0*/ npc_sim_top__DOT__aw_now;
        CData/*0:0*/ npc_sim_top__DOT__w_now;
        CData/*3:0*/ npc_sim_top__DOT__eff_wstrb;
        CData/*3:0*/ npc_sim_top__DOT__eff_wid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__io_master_rlast;
        CData/*3:0*/ npc_sim_top__DOT__u_cpu__DOT__alu_op;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__reg_write_en;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__pc_src;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__wb_src;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__csr_write_en;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ecall_taken;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__mret_taken;
        CData/*2:0*/ npc_sim_top__DOT__u_cpu__DOT__csr_funct3;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ifu_fault;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__mem_we;
        CData/*2:0*/ npc_sim_top__DOT__u_cpu__DOT__mem_type;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__mem_re;
        CData/*3:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_wstrb;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_rresp;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_bresp;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_arvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_arready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_rvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_rready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_awvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_awready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_wvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_wready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_bvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_bready;
        CData/*3:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_wstrb;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_rresp;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_bresp;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_arvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_arready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_rvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_rready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_awvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_awready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_wvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_wready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_bvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_bready;
        CData/*3:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_wstrb;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_rresp;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_bresp;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_arvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_arready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_rvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_rready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_awvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_awready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_wvalid;
    };
    struct {
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_wready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_bvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_bready;
        CData/*3:0*/ npc_sim_top__DOT__u_cpu__DOT__se_wstrb;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__se_rresp;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__se_bresp;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_arvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_arready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_rvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_rready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_awvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_awready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_wvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_wready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_bvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__se_bready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__commit_valid_reg;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__exc_taken;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__inst_valid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_done;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__load_fault;
        CData/*2:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__lsu_state;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_done;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_done;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__aw_fire;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__w_fire;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__b_fire;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__r_fire;
        CData/*7:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__byte_data;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__state;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__awready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__wready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__r_pending;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__aw_got;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__w_got;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__b_pending;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_arready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_rvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_awready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_wready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__s0_bvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__state;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__target_q;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__lock_write;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_rd;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_rd;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s0_wr;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__sel_s1_wr;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_arvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_rready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_rready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_awvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_bready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_arready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_rready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awready;
        CData/*3:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wstrb;
    };
    struct {
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_bready;
        CData/*2:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_arsize;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__arb_state;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__lock_write;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__last_grant;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wr_req;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__choose_m1;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__r_done;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__b_done;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_rd;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m0_wr;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_rd;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__sel_m1_wr;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_arready;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rvalid;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ifu_rready;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__state;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__bypass_q;
        CData/*1:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_rresp_q;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_cacheable;
        CData/*0:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__ar_hit;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_1;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_2;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_3;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_5;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_7;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_8;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_9;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_10;
        CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_11;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clock__0;
        CData/*0:0*/ __Vtrigprevexpr___TOP__reset__0;
        CData/*0:0*/ __VicoDidInit;
        CData/*0:0*/ __Vtrigprevexpr___TOP__clock__1;
        SData/*11:0*/ npc_sim_top__DOT__u_cpu__DOT__csr_addr;
        SData/*15:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_lsu__DOT__unnamedblk1__DOT__half_data;
        SData/*15:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__valid_arr;
        IData/*31:0*/ npc_sim_top__DOT__r_next_addr;
        IData/*31:0*/ npc_sim_top__DOT__r_data_q;
        IData/*31:0*/ npc_sim_top__DOT__aw_addr_q;
        IData/*31:0*/ npc_sim_top__DOT__w_data_q;
        IData/*31:0*/ npc_sim_top__DOT__eff_waddr;
        IData/*31:0*/ npc_sim_top__DOT__eff_wdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__next_pc;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__alu_in1;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__alu_in2;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_araddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_rdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_awaddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s0_wdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_araddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_rdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_awaddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s1_wdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_araddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_rdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_awaddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__s2_wdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__se_araddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__se_rdata;
    };
    struct {
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__se_awaddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__se_wdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__clint_rdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__mem_rdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__dbg_i;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__i;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__csr_rdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mtvec;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mepc;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mcause;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__r_mstatus;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_alu__DOT__alu_in2;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__inst;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs1_data;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__rs2_data;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__imm;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_idu__DOT__i_imm;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__pc_reg;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_ifu__DOT__inst_reg;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_xbar__DOT__req_addr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m0_radata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_araddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__m1_wdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_araddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_awaddr;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_axi_arbiter__DOT__s_wdata;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__req_addr_q;
        IData/*31:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__resp_data_q;
        QData/*63:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_csr__DOT__mcycle;
        QData/*63:0*/ npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_clint__DOT__mtime;
        VlUnpacked<IData/*31:0*/, 16> npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_rf__DOT__rf;
        VlUnpacked<IData/*31:0*/, 16> npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__inst_arr;
        VlUnpacked<IData/*25:0*/, 16> npc_sim_top__DOT__u_cpu__DOT__ysyx_25110285_icache__DOT__tag_arr;
        VlUnpacked<QData/*63:0*/, 1> __VstlTriggered;
        VlUnpacked<QData/*63:0*/, 2> __VicoTriggered;
        VlUnpacked<QData/*63:0*/, 1> __VactTriggered;
        VlUnpacked<QData/*63:0*/, 1> __VnbaTriggered;
        VlUnpacked<CData/*0:0*/, 3> __Vm_traceActivity;
    };

    // INTERNAL VARIABLES
    Vnpc_sim_top__Syms* vlSymsp;
    const char* vlNamep;

    // CONSTRUCTORS
    Vnpc_sim_top___024root(Vnpc_sim_top__Syms* symsp, const char* namep);
    ~Vnpc_sim_top___024root();
    VL_UNCOPYABLE(Vnpc_sim_top___024root);

    // INTERNAL METHODS
    void __Vconfigure(bool first);
};


#endif  // guard
