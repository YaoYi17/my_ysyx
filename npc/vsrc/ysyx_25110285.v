//defines.v
`ifndef ysyx_25110285___DEFINES_V__
`define ysyx_25110285___DEFINES_V__

`ifdef NPC_SIM
`define ysyx_25110285_RESET_PC 32'h8000_0000
`else
`define ysyx_25110285_RESET_PC 32'h3000_0000
`endif

`ifndef ysyx_25110285_ICACHE_OFFSET_WIDTH
`define ysyx_25110285_ICACHE_OFFSET_WIDTH 4
`endif

`ifndef ysyx_25110285_ICACHE_INDEX_WIDTH
`define ysyx_25110285_ICACHE_INDEX_WIDTH 1
`endif

`define ysyx_25110285_MEM_TYPE_WORD 3'b000
`define ysyx_25110285_MEM_TYPE_HALF 3'b001
`define ysyx_25110285_MEM_TYPE_BYTE 3'b010
`define ysyx_25110285_MEM_TYPE_BYTE_U 3'b011
`define ysyx_25110285_MEM_TYPE_HALF_U 3'b100

`define ysyx_25110285_WB_ALU 2'b00
`define ysyx_25110285_WB_PC  2'b01
`define ysyx_25110285_WB_MEM 2'b10

`define ysyx_25110285_OP_I_IMM    7'b0010011  // ADDI, XORI, ANDI, ORI, SLLI, SLTI, SLTIU, SRLI, SRAI
`define ysyx_25110285_OP_I_LOAD   7'b0000011  // LW, LB, LBU, LH, LHU
`define ysyx_25110285_OP_I_JALR   7'b1100111  // JALR
`define ysyx_25110285_OP_R        7'b0110011  // ADD, SUB, SLT, XOR, OR, SLL, SRA, SRL, AND, SLTU
`define ysyx_25110285_OP_S        7'b0100011  // SW, SH, SB
`define ysyx_25110285_OP_U_LUI    7'b0110111  // LUI 
`define ysyx_25110285_OP_U_AUIPC  7'b0010111  // AUIPC
`define ysyx_25110285_OP_J        7'b1101111  // JAL
`define ysyx_25110285_OP_B        7'b1100011  // BEQ, BNE, BLT, BGE, BLTU, BGEU
`define ysyx_25110285_OP_SYSEMTE  7'b1110011  // ebreak, ecall

`define ysyx_25110285_OP_FENCE    7'b0001111
`define ysyx_25110285_F3_FENCE_I  3'b001
//I_IMM
`define ysyx_25110285_F3_ADDI      3'b000
`define ysyx_25110285_F3_XORI      3'b100
`define ysyx_25110285_F3_ANDI      3'b111
`define ysyx_25110285_F3_SR        3'b101
`define ysyx_25110285_F3_SLLI      3'b001
`define ysyx_25110285_F3_ORI       3'b110
`define ysyx_25110285_F3_SLTI      3'b010
`define ysyx_25110285_F3_SLTIU     3'b011
`define ysyx_25110285_F6_SRAI      6'b010000
`define ysyx_25110285_F6_SRLI      6'b000000
`define ysyx_25110285_F7_SLLI      7'b0000000
//I_LOAD
`define ysyx_25110285_F3_LB        3'b000
`define ysyx_25110285_F3_LH        3'b001
`define ysyx_25110285_F3_LW        3'b010
`define ysyx_25110285_F3_LBU       3'b100
`define ysyx_25110285_F3_LHU       3'b101
//I_JALR
`define ysyx_25110285_F3_JALR      3'b000
//R
`define ysyx_25110285_F3_ADD_SUB   3'b000
`define ysyx_25110285_F3_AND       3'b111
`define ysyx_25110285_F3_OR        3'b110
`define ysyx_25110285_F3_SLL       3'b001
`define ysyx_25110285_F3_SLT       3'b010
`define ysyx_25110285_F3_SLTU      3'b011
`define ysyx_25110285_F3_SRA_SRL   3'b101
`define ysyx_25110285_F3_XOR       3'b100
`define ysyx_25110285_F7_ADD       7'b0000000
`define ysyx_25110285_F7_SUB       7'b0100000
`define ysyx_25110285_F7_SRA       7'b0100000
`define ysyx_25110285_F7_SRL       7'b0000000
//S
`define ysyx_25110285_F3_SB        3'b000
`define ysyx_25110285_F3_SH        3'b001
`define ysyx_25110285_F3_SW        3'b010
//B
`define ysyx_25110285_F3_BEQ       3'b000
`define ysyx_25110285_F3_BNE       3'b001
`define ysyx_25110285_F3_BLT       3'b100
`define ysyx_25110285_F3_BGE       3'b101
`define ysyx_25110285_F3_BGEU      3'b111
`define ysyx_25110285_F3_BLTU      3'b110

`define ysyx_25110285_REG_ADDR_WIDTH 4
`define ysyx_25110285_REG_DATA_WIDTH 32

`define ysyx_25110285_ALU_OP_ADD  4'b0000
`define ysyx_25110285_ALU_OP_SUB  4'b0001
`define ysyx_25110285_ALU_OP_SRL  4'b0010
`define ysyx_25110285_ALU_OP_SLL  4'b0011
`define ysyx_25110285_ALU_OP_SLTU 4'b0100
`define ysyx_25110285_ALU_OP_SLT  4'b0101
`define ysyx_25110285_ALU_OP_XOR  4'b0110
`define ysyx_25110285_ALU_OP_OR   4'b0111
`define ysyx_25110285_ALU_OP_AND  4'b1000
`define ysyx_25110285_ALU_OP_LUI  4'b1001
`define ysyx_25110285_ALU_OP_SRA  4'b1010

`define ysyx_25110285_WB_CSR     2'b11

`define ysyx_25110285_F3_CSRRW   3'b001 
`define ysyx_25110285_F3_CSRRS   3'b010

`define ysyx_25110285_CSR_MCYCLE  12'hB00
`define ysyx_25110285_CSR_MCYCLEH 12'hB80

`define ysyx_25110285_CSR_MVENDORID 12'hF11
`define ysyx_25110285_CSR_MARCHID   12'hF12

`define ysyx_25110285_CSR_MTVEC   12'h305
`define ysyx_25110285_CSR_MEPC    12'h341
`define ysyx_25110285_CSR_MCAUSE  12'h342
`define ysyx_25110285_CSR_MSTATUS 12'h300

`define ysyx_25110285_CSR_IDX_NONE      4'd0
`define ysyx_25110285_CSR_IDX_MCYCLE    4'd1
`define ysyx_25110285_CSR_IDX_MCYCLEH   4'd2
`define ysyx_25110285_CSR_IDX_MVENDORID 4'd3
`define ysyx_25110285_CSR_IDX_MARCHID   4'd4
`define ysyx_25110285_CSR_IDX_MTVEC     4'd5
`define ysyx_25110285_CSR_IDX_MEPC      4'd6
`define ysyx_25110285_CSR_IDX_MCAUSE    4'd7
`define ysyx_25110285_CSR_IDX_MSTATUS   4'd8

`define ysyx_25110285_SRC1_RS1  2'b00
`define ysyx_25110285_SRC1_PC   2'b01
`define ysyx_25110285_SRC1_ZERO 2'b10

`define ysyx_25110285_SRC2_RS2  1'b0
`define ysyx_25110285_SRC2_IMM  1'b1

`endif

//dpi.vh
`ifndef ysyx_25110285___NPC_DPI_VH__
`define ysyx_25110285___NPC_DPI_VH__

`ifdef NPC_DPI
import "DPI-C" function void trace_mem(input bit is_write, input int addr, input int data, input int len);
import "DPI-C" function void trace_inst(input int pc, input int inst, input int next_pc);
import "DPI-C" function void perf_commit_inst(input int pc, input int inst, input int next_pc);
import "DPI-C" function void dpi_sync_state(
    input bit commit_valid,
    input int commit_pc,
    input int pc,
    input int mstatus,
    input int mtvec,
    input int mepc,
    input int mcause
);
import "DPI-C" function void dpi_sync_gpr(input int idx, input int val);
import "DPI-C" function void set_npc_state(input int state);

import "DPI-C" function void perf_ifu_tick(
    input int state,
    input bit ar_fire,
    input bit r_fire,
    input bit is_drop,
    input bit rvalid,
    input int pc
);

import "DPI-C" function void perf_lsu_tick(
    input int lsu_state,
    input bit exec_valid,
    input bit mem_re,
    input bit mem_we,
    input bit r_fire,
    input bit b_fire,
    input int addr
);

import "DPI-C" function void perf_icache_tick(
    input int state,
    input bit ar_fire,
    input bit r_fire,
    input bit cacheable,
    input bit hit,
    input int araddr,
    input int offset_w,
    input int index_w
);

import "DPI-C" function void perf_pipe_tick(
    input bit if_to_id_valid,
    input bit if_to_id_ready,
    input bit ifu_in_idle,
    input bit ifu_drop_resp,
    input int ifu_inflight_pc,

    input bit id_valid,
    input bit id_hazard_stall,
    input bit raw_ex,
    input bit ex_is_load,
    input bit raw_ls,
    input bit ls_is_load,
    input bit raw_wb,
    input bit csr_hazard,
    input bit id_to_ex_valid,
    input bit id_to_ex_ready,

    input bit ex_valid,
    input bit ex_to_ls_ready,

    input bit ls_valid,
    input bit ls_to_wb_valid,
    input bit ls_to_wb_ready,
    input bit ls_is_store,
    input bit ls_is_branch,
    input bit ls_pc_src,
    input bit ls_exc_taken,

    input bit ls_flush,
    input bit ex_flush,
    input int flush_cause,

    input bit wb_valid
);

import "DPI-C" function void perf_arb_tick(
    input int arb_state,
    input bit m0_req,
    input bit m1_req,
    input bit choose_m1
);

import "DPI-C" function void difftest_skip_mmio();

`endif

`endif

//ysyx_25110285.v
module ysyx_25110285(
    input clock,
    input reset,
    input io_interrupt,

//AXI4 Master总线
    input         io_master_awready,
    output        io_master_awvalid,
    output [31:0] io_master_awaddr,
    output [3:0]  io_master_awid,
    output [7:0]  io_master_awlen,
    output [2:0]  io_master_awsize,
    output [1:0]  io_master_awburst,
    input         io_master_wready,
    output        io_master_wvalid,
    output [31:0] io_master_wdata,
    output [3:0]  io_master_wstrb,
    output        io_master_wlast,
    output        io_master_bready,
    input         io_master_bvalid,
    input  [1:0]  io_master_bresp,
    input  [3:0]  io_master_bid,
    input         io_master_arready,
    output        io_master_arvalid,
    output [31:0] io_master_araddr,
    output [3:0]  io_master_arid,
    output [7:0]  io_master_arlen,
    output [2:0]  io_master_arsize,
    output [1:0]  io_master_arburst,
    output        io_master_rready,
    input         io_master_rvalid,
    input  [1:0]  io_master_rresp,
    input  [31:0] io_master_rdata,
    input         io_master_rlast,
    input  [3:0]  io_master_rid,

 //AXI4 Slave总线
    output        io_slave_awready,
    input         io_slave_awvalid,
    input  [31:0] io_slave_awaddr,
    input  [3:0]  io_slave_awid,
    input  [7:0]  io_slave_awlen,
    input  [2:0]  io_slave_awsize,
    input  [1:0]  io_slave_awburst,
    output        io_slave_wready,
    input         io_slave_wvalid,
    input  [31:0] io_slave_wdata,
    input  [3:0]  io_slave_wstrb,
    input         io_slave_wlast,
    input         io_slave_bready,
    output        io_slave_bvalid,
    output [1:0]  io_slave_bresp,
    output [3:0]  io_slave_bid,
    output        io_slave_arready,
    input         io_slave_arvalid,
    input  [31:0] io_slave_araddr,
    input  [3:0]  io_slave_arid,
    input  [7:0]  io_slave_arlen,
    input  [2:0]  io_slave_arsize,
    input  [1:0]  io_slave_arburst,
    input         io_slave_rready,
    output        io_slave_rvalid,
    output [1:0]  io_slave_rresp,
    output [31:0] io_slave_rdata,
    output        io_slave_rlast,
    output [3:0]  io_slave_rid

);

    wire inst_done;

    // ---- IF 级信号 (IFU -> IDU) ----
    wire [31:0] ifu_pc;
    wire [31:0] ifu_inst;
    wire        ifu_fault;
    wire        if_to_id_valid;
    wire        if_to_id_ready;

    // ---- ID 级信号 (IDU -> EXU) ----
    wire        id_to_ex_valid;
    wire        id_to_ex_ready;
    wire [31:0] id_pc;
    wire [31:0] id_inst;
    wire        id_ifu_fault;

    wire [3:0]  id_rs1_addr, id_rs2_addr, id_rd_addr;
    wire [31:0] id_rs1_data, id_rs2_data;
    wire [31:0] id_imm;
    wire [3:0]  id_alu_op;
    wire [1:0]  id_alu_src1_sel;
    wire        id_alu_src2_sel;
    wire        id_is_branch, id_is_jal, id_is_jalr;
    wire [2:0]  id_branch_funct3;
    wire        id_rs1_used, id_rs2_used;

    wire        id_reg_write_en;
    wire [1:0]  id_wb_src;
    wire        id_ls_we, id_ls_re;
    wire [2:0]  id_ls_type;

    wire [3:0]  id_csr_addr;
    wire        id_csr_write_en;
    wire        id_is_csrrw;

    wire        id_ebreak_taken;
    wire        id_ecall_taken;
    wire        id_mret_taken;
    wire        id_fence_i_taken;

    // ---- EX 级信号 (EXU -> LSU) ----
    wire        ex_to_ls_valid;
    wire        ex_to_ls_ready;
    wire [31:0] ex_pc;
    wire [31:0] ex_inst;
    wire        ex_ifu_fault;

    wire [31:0] ex_alu_res;
    wire [31:0] ex_rs2_data;
    wire [3:0]  ex_rd_addr;
    wire        ex_pc_src;

    wire        ex_reg_write_en;
    wire [1:0]  ex_wb_src;
    wire        ex_ls_we, ex_ls_re;
    wire [2:0]  ex_ls_type;

    wire [3:0]  ex_csr_addr;
    wire        ex_csr_write_en;

    wire        ex_ebreak_taken;
    wire        ex_ecall_taken;
    wire        ex_mret_taken;
    wire        ex_fence_i_taken;

    wire ifu_pred_taken, id_pred_taken, ex_pred_taken;
    wire ex_is_branch,   ex_is_jal,     ex_is_jalr;

    // ---- LS 级信号 (LSU -> WBU) ----
    wire        ls_valid;
    wire        ls_to_wb_valid;
    wire        ls_to_wb_ready;
    wire [31:0] ls_pc;
    wire [31:0] ls_inst;
    wire        ls_ifu_fault;
    wire [31:0] ls_alu_res;
    wire [3:0]  ls_rd_addr;
    wire        ls_pc_src;

    wire        ls_reg_write_en;
    wire [1:0]  ls_wb_src;
    wire [31:0] ls_rdata;
    wire        load_fault, store_fault;
    wire        ls_is_mmio;

    wire [3:0]  ls_csr_addr;
    wire        ls_csr_write_en;
    wire [31:0] ls_csr_rdata;

    wire        ls_ebreak_taken;
    wire        ls_ecall_taken;
    wire        ls_mret_taken;
    wire        ls_fence_i_taken;

    //WB 级信号
    wire        wb_valid;
    wire [31:0] wb_pc;
    wire [31:0] wb_inst;
    wire [31:0] wb_next_pc;
    wire [3:0]  wb_rd_addr;
    wire        wb_reg_write_en;
    wire [31:0] final_wb_data;

    wire        wb_ebreak_taken;
    wire        wb_is_mmio;

    //ID 级数据前递 & 冒险 Stall 检测
    wire ex_writes_rd = ex_to_ls_valid && ex_reg_write_en && (ex_rd_addr != 4'b0);
    wire ls_writes_rd = ls_valid       && ls_reg_write_en && (ls_rd_addr != 4'b0);
    wire wb_writes_rd = wb_valid       && wb_reg_write_en && (wb_rd_addr != 4'b0);

    wire ex_is_load   = ex_to_ls_valid && (ex_wb_src == `ysyx_25110285_WB_MEM);
    wire ls_is_load   = ls_valid       && (ls_wb_src == `ysyx_25110285_WB_MEM);

    // 可前递命中
    wire fwd_ex_rs1   = ex_writes_rd && !ex_is_load && (id_rs1_addr == ex_rd_addr);
    wire fwd_ex_rs2   = ex_writes_rd && !ex_is_load && (id_rs2_addr == ex_rd_addr);
    wire fwd_ls_rs1   = ls_writes_rd && !ls_is_load && (id_rs1_addr == ls_rd_addr);
    wire fwd_ls_rs2   = ls_writes_rd && !ls_is_load && (id_rs2_addr == ls_rd_addr);
    wire fwd_wb_rs1   = wb_writes_rd                && (id_rs1_addr == wb_rd_addr);
    wire fwd_wb_rs2   = wb_writes_rd                && (id_rs2_addr == wb_rd_addr);

    // 仅剩不可前递的 Load-Use 停顿
    wire raw_ex_load  = ex_writes_rd && ex_is_load &&
                        ((id_rs1_used && (id_rs1_addr == ex_rd_addr)) ||
                         (id_rs2_used && (id_rs2_addr == ex_rd_addr)));
    wire raw_ls_load  = ls_writes_rd && ls_is_load &&
                        ((id_rs1_used && !fwd_ex_rs1 && (id_rs1_addr == ls_rd_addr)) ||
                         (id_rs2_used && !fwd_ex_rs2 && (id_rs2_addr == ls_rd_addr)));

    wire csr_hazard   = (ex_to_ls_valid && (ex_csr_write_en || ex_mret_taken || (ex_wb_src == `ysyx_25110285_WB_CSR))) ||
                        (ls_valid       && (ls_csr_write_en || ls_mret_taken || (ls_wb_src == `ysyx_25110285_WB_CSR)));

    wire id_hazard_stall = raw_ex_load || raw_ls_load || csr_hazard;

    assign inst_done = wb_valid;

    `ifdef NPC_DPI
        wire [31:0] gpr [15:0];
    `endif

    wire [2:0] ifu_arsize, ifu_awsize;
    wire [2:0] lsu_arsize, lsu_awsize;
    wire [2:0] s_arsize, s_awsize;

    wire [31:0] csr_rdata;
    wire [31:0] csr_mtvec, csr_mepc, csr_mcause, csr_mstatus;
    wire [63:0] csr_mcycle;

    //LS 级统一异常 & 跳转 & Flush 逻辑
    wire        ls_fire      = ls_to_wb_valid && ls_to_wb_ready;
    wire        ls_exc_taken = ls_ifu_fault || load_fault || store_fault || ls_ecall_taken;
    wire [3:0]  ls_exc_cause = ls_ifu_fault   ? 4'd1  :
                               ls_ecall_taken ? 4'd11 :
                               load_fault     ? 4'd5  : 4'd7;

    wire [31:0] ls_target      = ls_alu_res & 32'hfffffffe;
    wire [31:0] ls_next_pc     = ls_exc_taken  ? csr_mtvec      :
                                 ls_mret_taken ? csr_mepc       :
                                 ls_pc_src     ? ls_target      :
                                                 (ls_pc + 32'd4);
    wire [31:0] ls_redirect_pc = ls_exc_taken  ? csr_mtvec      :
                                 ls_mret_taken ? csr_mepc       :
                                                 ls_csr_rdata;

    wire        ls_flush       = ls_fire && (ls_exc_taken || ls_mret_taken || ls_fence_i_taken || ls_ebreak_taken);
    wire        ex_fire        = ex_to_ls_valid && ex_to_ls_ready;
    wire [31:0] ex_pc_plus4    = ex_pc + 32'd4;
    wire [31:0] ex_target      = ex_alu_res & 32'hfffffffe;
    wire [31:0] ex_real_nextpc = ex_pc_src ? ex_target : ex_pc_plus4;
    wire        ex_mispred     = (ex_pred_taken != ex_pc_src);
    wire        ex_flush       = ex_fire && !ls_flush && ex_mispred;
    wire        flush          = ls_flush || ex_flush;
    wire [31:0] redirect_pc    = ls_flush ? ls_redirect_pc : ex_real_nextpc;

    //前递数据选择
    wire [31:0] ex_fwd_data = (ex_wb_src == `ysyx_25110285_WB_PC) ? ex_pc_plus4 : ex_alu_res;

    wire [31:0] ls_fwd_data = (ls_wb_src == `ysyx_25110285_WB_PC) ? ls_csr_rdata : ls_alu_res;

    wire [31:0] id_rs1_fwd  = fwd_ex_rs1 ? ex_fwd_data   :
                              fwd_ls_rs1 ? ls_fwd_data   :
                              fwd_wb_rs1 ? final_wb_data :
                                           id_rs1_data;

    wire [31:0] id_rs2_fwd  = fwd_ex_rs2 ? ex_fwd_data   :
                              fwd_ls_rs2 ? ls_fwd_data   :
                              fwd_wb_rs2 ? final_wb_data :
                                           id_rs2_data;

    // ---- IFU <-> u_isram AXI4-Lite 总线连线 ----
    wire [31:0] ifu_araddr;
    wire        ifu_arvalid;
    wire        ifu_arready;
    wire [31:0] ifu_rdata;
    wire [1:0]  ifu_rresp;
    wire        ifu_rvalid;
    wire        ifu_rready;
    wire [31:0] ifu_awaddr;
    wire        ifu_awvalid;
    wire        ifu_awready;
    wire [31:0] ifu_wdata;
    wire [3:0]  ifu_wstrb;
    wire        ifu_wvalid;
    wire        ifu_wready;
    wire [1:0]  ifu_bresp;
    wire        ifu_bvalid;
    wire        ifu_bready;

    // ---- iCache <-> axi_arbiter 读通道连线 ----
    wire [31:0] icache_araddr;
    wire        icache_arvalid;
    wire [2:0]  icache_arsize;
    wire [7:0]  icache_arlen;
    wire [1:0]  icache_arburst;
    wire        icache_arready;
    wire [31:0] icache_rdata;
    wire [1:0]  icache_rresp;
    wire        icache_rvalid;
    wire        icache_rlast;
    wire        icache_rready;

    // ---- LSU <-> u_dsram AXI4-Lite 总线连线 ----
    wire [31:0] lsu_araddr;
    wire        lsu_arvalid;
    wire        lsu_arready;
    wire [31:0] lsu_rdata;
    wire [1:0]  lsu_rresp;
    wire        lsu_rvalid;
    wire        lsu_rlast;
    wire        lsu_rready;
    wire [31:0] lsu_awaddr;
    wire        lsu_awvalid;
    wire        lsu_awready;
    wire [31:0] lsu_wdata;
    wire [3:0]  lsu_wstrb;
    wire        lsu_wvalid;
    wire        lsu_wready;
    wire [1:0]  lsu_bresp;
    wire        lsu_bvalid;
    wire        lsu_bready;

    // ---- axi_arbiter <-> axi_bar 总线连线 ----
    wire [31:0] s_araddr;
    wire [7:0]  s_arlen;
    wire [1:0]  s_arburst;
    wire        s_arvalid;
    wire        s_arready;
    wire [31:0] s_rdata;
    wire [1:0]  s_rresp;
    wire        s_rvalid;
    wire        s_rlast;
    wire        s_rready;
    wire [31:0] s_awaddr;
    wire        s_awvalid;
    wire        s_awready;
    wire [31:0] s_wdata;
    wire [3:0]  s_wstrb;
    wire        s_wvalid;
    wire        s_wready;
    wire [1:0]  s_bresp;
    wire        s_bvalid;
    wire        s_bready;

    ysyx_25110285_icache #(
        .OFFSET_WIDTH(`ysyx_25110285_ICACHE_OFFSET_WIDTH),
        .INDEX_WIDTH (`ysyx_25110285_ICACHE_INDEX_WIDTH)
    ) ysyx_25110285_icache (

        .fence_i_flush(ls_fire && ls_fence_i_taken),

        .clk         (clock),
        .rst         (reset),

        .ifu_araddr  (ifu_araddr),
        .ifu_arvalid (ifu_arvalid),
        .ifu_arready (ifu_arready),
        .ifu_rdata   (ifu_rdata),
        .ifu_rresp   (ifu_rresp),
        .ifu_rvalid  (ifu_rvalid),
        .ifu_rready  (ifu_rready),

        .mem_araddr  (icache_araddr),
        .mem_arvalid (icache_arvalid),
        .mem_arsize  (icache_arsize),
        .mem_arlen   (icache_arlen),
        .mem_arburst (icache_arburst),
        .mem_arready (icache_arready),
        .mem_rdata   (icache_rdata),
        .mem_rresp   (icache_rresp),
        .mem_rvalid  (icache_rvalid),
        .mem_rlast   (icache_rlast),
        .mem_rready  (icache_rready)
    );

    ysyx_25110285_axi_arbiter ysyx_25110285_axi_arbiter (
        .clk        (clock),
        .rst        (reset),
        .m0_araddr  (icache_araddr),
        .m0_arvalid (icache_arvalid),
        .m0_arready (icache_arready),
        .m0_radata  (icache_rdata),
        .m0_rresp   (icache_rresp),
        .m0_rvalid  (icache_rvalid),
        .m0_rlast   (icache_rlast),
        .m0_rready  (icache_rready),
        .m0_awaddr  (ifu_awaddr),
        .m0_awvalid (ifu_awvalid),
        .m0_awready (ifu_awready),
        .m0_wdata   (ifu_wdata),
        .m0_wstrb   (ifu_wstrb),
        .m0_wvalid  (ifu_wvalid),
        .m0_wready  (ifu_wready),
        .m0_bresp   (ifu_bresp),
        .m0_bvalid  (ifu_bvalid),
        .m0_bready  (ifu_bready),
        .m0_arsize  (icache_arsize),
        .m0_arlen   (icache_arlen),
        .m0_arburst (icache_arburst),
        .m0_awsize  (ifu_awsize),

        .m1_araddr  (lsu_araddr),
        .m1_arvalid (lsu_arvalid),
        .m1_arready (lsu_arready),
        .m1_radata  (lsu_rdata),
        .m1_rresp   (lsu_rresp),
        .m1_rvalid  (lsu_rvalid),
        .m1_rlast   (lsu_rlast),
        .m1_rready  (lsu_rready),
        .m1_awaddr  (lsu_awaddr),
        .m1_awvalid (lsu_awvalid),
        .m1_awready (lsu_awready),
        .m1_wdata   (lsu_wdata),
        .m1_wstrb   (lsu_wstrb),
        .m1_wvalid  (lsu_wvalid),
        .m1_wready  (lsu_wready),
        .m1_bresp   (lsu_bresp),
        .m1_bvalid  (lsu_bvalid),
        .m1_bready  (lsu_bready),
        .m1_arsize  (lsu_arsize),
        .m1_arlen   (8'd0),
        .m1_arburst (2'b01),
        .m1_awsize  (lsu_awsize),

        .s_araddr   (s_araddr),
        .s_arvalid  (s_arvalid),
        .s_arready  (s_arready),
        .s_rdata    (s_rdata),
        .s_rresp    (s_rresp),
        .s_rvalid   (s_rvalid),
        .s_rlast    (s_rlast),
        .s_rready   (s_rready),
        .s_awaddr   (s_awaddr),
        .s_awvalid  (s_awvalid),
        .s_awready  (s_awready),
        .s_wdata    (s_wdata),
        .s_wstrb    (s_wstrb),
        .s_wvalid   (s_wvalid),
        .s_wready   (s_wready),
        .s_bresp    (s_bresp),
        .s_bvalid   (s_bvalid),
        .s_bready   (s_bready),
        .s_arsize   (s_arsize),
        .s_arlen    (s_arlen),
        .s_arburst  (s_arburst),
        .s_awsize   (s_awsize)
    );

    wire [31:0] clint_araddr, clint_rdata, clint_awaddr, clint_wdata;
    wire [3:0]  clint_wstrb; 
    wire [1:0]  clint_rresp, clint_bresp;
    wire        clint_arvalid, clint_arready, clint_rvalid, clint_rready;
    wire        clint_awvalid, clint_awready, clint_wvalid, clint_wready, clint_bvalid, clint_bready;

    ysyx_25110285_axi_bar ysyx_25110285_xbar (
        .clk        (clock),
        .rst        (reset),
        // 上游接 u_axi_arbiter
        .m_araddr   (s_araddr),  .m_arsize   (s_arsize),
        .m_arlen    (s_arlen),   .m_arburst  (s_arburst),
        .m_arvalid  (s_arvalid), .m_arready  (s_arready),
        .m_rdata    (s_rdata),   .m_rresp    (s_rresp),
        .m_rvalid   (s_rvalid),  .m_rlast    (s_rlast),   .m_rready   (s_rready),
        .m_awaddr   (s_awaddr),  .m_awsize   (s_awsize),  .m_awvalid  (s_awvalid),  .m_awready  (s_awready),
        .m_wdata    (s_wdata),   .m_wstrb    (s_wstrb),   .m_wvalid   (s_wvalid),   .m_wready   (s_wready),
        .m_bresp    (s_bresp),   .m_bvalid   (s_bvalid),  .m_bready   (s_bready),

        // S0 -> 直接接顶层 io_master_* (去往 ysyxSoC)
        .s0_araddr  (io_master_araddr),  .s0_arsize  (io_master_arsize),
        .s0_arlen   (io_master_arlen),   .s0_arburst (io_master_arburst),
        .s0_arvalid (io_master_arvalid), .s0_arready (io_master_arready),
        .s0_rdata   (io_master_rdata),   .s0_rresp   (io_master_rresp),
        .s0_rvalid  (io_master_rvalid),  .s0_rlast   (io_master_rlast),  .s0_rready  (io_master_rready),
        .s0_awaddr  (io_master_awaddr),  .s0_awsize  (io_master_awsize),
        .s0_awvalid (io_master_awvalid), .s0_awready (io_master_awready),
        .s0_wdata   (io_master_wdata),   .s0_wstrb   (io_master_wstrb),
        .s0_wvalid  (io_master_wvalid),  .s0_wready  (io_master_wready),
        .s0_bresp   (io_master_bresp),   .s0_bvalid  (io_master_bvalid), .s0_bready  (io_master_bready),

        // S1 -> 核内 CLINT
        .s1_araddr  (clint_araddr),  .s1_arvalid (clint_arvalid), .s1_arready (clint_arready),
        .s1_rdata   (clint_rdata),   .s1_rresp   (clint_rresp),   .s1_rvalid  (clint_rvalid),  .s1_rready (clint_rready),
        .s1_awaddr  (clint_awaddr),  .s1_awvalid (clint_awvalid), .s1_awready (clint_awready),
        .s1_wdata   (clint_wdata),   .s1_wstrb   (clint_wstrb),   .s1_wvalid  (clint_wvalid),  .s1_wready (clint_wready),
        .s1_bresp   (clint_bresp),   .s1_bvalid  (clint_bvalid),  .s1_bready  (clint_bready)
    );

    // 补齐 AXI4 扩展常量信号
    assign io_master_arid    = 4'd0;
    assign io_master_awid    = 4'd0;
    assign io_master_awlen   = 8'd0;
    assign io_master_awburst = 2'b01; // INCR
    assign io_master_wlast   = 1'b1;

    // io_slave_* 全部置零
    assign io_slave_awready = 1'b0;
    assign io_slave_wready  = 1'b0;
    assign io_slave_bvalid  = 1'b0;
    assign io_slave_bresp   = 2'b0;
    assign io_slave_bid     = 4'b0;
    assign io_slave_arready = 1'b0;
    assign io_slave_rvalid  = 1'b0;
    assign io_slave_rresp   = 2'b0;
    assign io_slave_rdata   = 32'b0;
    assign io_slave_rlast   = 1'b0;
    assign io_slave_rid     = 4'b0;

    ysyx_25110285_clint ysyx_25110285_clint (
    .clk(clock),
    .rst(reset),
    .mtime_in(csr_mcycle),
    .araddr(clint_araddr),
    .arvalid(clint_arvalid), 
    .arready(clint_arready),
    .rdata (clint_rdata),  
    .rresp  (clint_rresp),   
    .rvalid (clint_rvalid),  
    .rready(clint_rready),
    .awaddr(clint_awaddr), 
    .awvalid(clint_awvalid), 
    .awready(clint_awready),
    .wdata (clint_wdata),  
    .wstrb  (clint_wstrb),   
    .wvalid (clint_wvalid),  
    .wready(clint_wready),
    .bresp (clint_bresp),  
    .bvalid (clint_bvalid),  
    .bready (clint_bready)
    );

    //取指
    ysyx_25110285_ifu ysyx_25110285_ifu(
        .clk            (clock),
        .rst            (reset),
        .ifu_pc         (ifu_pc),
        .ifu_inst       (ifu_inst),
        .ifu_fault      (ifu_fault),
        .ifu_pred_taken (ifu_pred_taken),
        .araddr         (ifu_araddr),
        .arvalid        (ifu_arvalid),
        .arready        (ifu_arready),
        .rdata          (ifu_rdata),
        .rresp          (ifu_rresp),
        .rvalid         (ifu_rvalid),
        .rready         (ifu_rready),
        .awaddr         (ifu_awaddr),
        .awvalid        (ifu_awvalid),
        .awready        (ifu_awready),
        .wdata          (ifu_wdata),
        .wstrb          (ifu_wstrb),
        .wvalid         (ifu_wvalid),
        .wready         (ifu_wready),
        .bresp          (ifu_bresp),
        .bvalid         (ifu_bvalid),
        .bready         (ifu_bready),
        .arsize         (ifu_arsize),
        .awsize         (ifu_awsize),

        .out_valid (if_to_id_valid),
        .out_ready (if_to_id_ready),

        .flush          (flush),
        .redirect_pc    (redirect_pc)
    );

    //译码
    ysyx_25110285_idu ysyx_25110285_idu(
        .rst            (reset),
        .clk            (clock),

        .in_valid       (if_to_id_valid),
        .in_ready       (if_to_id_ready),
        .out_valid      (id_to_ex_valid),
        .out_ready      (id_to_ex_ready),
        .flush          (flush),
        .hazard_stall   (id_hazard_stall),

        .ifu_pc         (ifu_pc),
        .ifu_inst       (ifu_inst),
        .ifu_fault      (ifu_fault),
        .ifu_pred_taken (ifu_pred_taken),
        .id_pred_taken  (id_pred_taken),
        .id_pc          (id_pc),
        .id_inst        (id_inst),
        .id_ifu_fault   (id_ifu_fault),

        .imm            (id_imm),
        .alu_src1_sel   (id_alu_src1_sel),
        .alu_src2_sel   (id_alu_src2_sel),
        .is_branch      (id_is_branch),
        .is_jal         (id_is_jal),
        .is_jalr        (id_is_jalr),
        .branch_funct3  (id_branch_funct3),
        .rs1_used       (id_rs1_used),
        .rs2_used       (id_rs2_used),

        .rs1_addr       (id_rs1_addr),
        .rs2_addr       (id_rs2_addr),
        .rd_addr        (id_rd_addr),
        .alu_op         (id_alu_op),
        .reg_write_en   (id_reg_write_en),
        .wb_src         (id_wb_src),
        .ls_write_en   (id_ls_we),
        .ls_read_en    (id_ls_re),
        .ls_type       (id_ls_type),
        .csr_addr       (id_csr_addr),
        .csr_write_en   (id_csr_write_en),
        .is_csrrw       (id_is_csrrw),
        .ebreak_taken   (id_ebreak_taken),
        .ecall_taken    (id_ecall_taken),
        .mret_taken     (id_mret_taken),
        .fence_i_taken  (id_fence_i_taken)
    );


    //执行
    ysyx_25110285_exu ysyx_25110285_exu(
        .clk              (clock),
        .rst              (reset),

        .in_valid         (id_to_ex_valid),
        .in_ready         (id_to_ex_ready),
        .in_pred_taken    (id_pred_taken),
        .ex_pred_taken    (ex_pred_taken),
        .ex_is_branch     (ex_is_branch),
        .ex_is_jal        (ex_is_jal),
        .ex_is_jalr       (ex_is_jalr),
        .out_valid        (ex_to_ls_valid),
        .out_ready        (ex_to_ls_ready),
        .flush            (flush),

        .in_pc            (id_pc),
        .in_inst          (id_inst),
        .in_ifu_fault     (id_ifu_fault),
        .in_rs1_data      (id_rs1_fwd),
        .in_rs2_data      (id_rs2_fwd),
        .in_imm           (id_imm),
        .in_rd_addr       (id_rd_addr),

        .in_alu_op        (id_alu_op),
        .in_alu_src1_sel  (id_alu_src1_sel),
        .in_alu_src2_sel  (id_alu_src2_sel),
        .in_is_branch     (id_is_branch),
        .in_is_jal        (id_is_jal),
        .in_is_jalr       (id_is_jalr),
        .in_branch_funct3 (id_branch_funct3),

        .in_reg_write_en  (id_reg_write_en),
        .in_wb_src        (id_wb_src),
        .in_ls_read_en   (id_ls_re),
        .in_ls_write_en  (id_ls_we),
        .in_ls_type      (id_ls_type),

        .in_csr_addr      (id_csr_addr),
        .in_csr_write_en  (id_csr_write_en),
        .in_is_csrrw      (id_is_csrrw),

        .in_ebreak_taken  (id_ebreak_taken),
        .in_ecall_taken   (id_ecall_taken),
        .in_mret_taken    (id_mret_taken),
        .in_fence_i_taken (id_fence_i_taken),

        .csr_rdata        (csr_rdata),

        .ex_pc            (ex_pc),
        .ex_inst          (ex_inst),
        .ex_ifu_fault     (ex_ifu_fault),
        .ex_alu_res       (ex_alu_res),
        .ex_rs2_data      (ex_rs2_data),
        .ex_rd_addr       (ex_rd_addr),
        .ex_pc_src        (ex_pc_src),

        .ex_reg_write_en  (ex_reg_write_en),
        .ex_wb_src        (ex_wb_src),
        .ex_ls_write_en  (ex_ls_we),
        .ex_ls_read_en   (ex_ls_re),
        .ex_ls_type      (ex_ls_type),

        .ex_csr_addr      (ex_csr_addr),
        .ex_csr_write_en  (ex_csr_write_en),

        .ex_ebreak_taken  (ex_ebreak_taken),
        .ex_ecall_taken   (ex_ecall_taken),
        .ex_mret_taken    (ex_mret_taken),
        .ex_fence_i_taken (ex_fence_i_taken)
    );

    //访存
    ysyx_25110285_lsu ysyx_25110285_lsu(
        .clk               (clock),
        .rst               (reset),

        .in_valid          (ex_to_ls_valid),
        .in_ready          (ex_to_ls_ready),
        .out_valid         (ls_to_wb_valid),
        .out_ready         (ls_to_wb_ready),
        .flush             (ls_flush),
        .ls_valid         (ls_valid),

        .in_pc             (ex_pc),
        .in_pc_plus4       (ex_pc_plus4),
        .in_inst           (ex_inst),
        .in_ifu_fault      (ex_ifu_fault),
        .in_alu_res        (ex_alu_res),
        .in_rs2_data       (ex_rs2_data),
        .in_rd_addr        (ex_rd_addr),
        .in_pc_src         (ex_pc_src),

        .in_reg_write_en   (ex_reg_write_en),
        .in_wb_src         (ex_wb_src),
        .in_ls_write_en   (ex_ls_we),
        .in_ls_read_en    (ex_ls_re),
        .in_ls_type       (ex_ls_type),

        .in_csr_addr       (ex_csr_addr),
        .in_csr_write_en   (ex_csr_write_en),
        .in_csr_rdata      (csr_rdata),

        .in_ebreak_taken   (ex_ebreak_taken),
        .in_ecall_taken    (ex_ecall_taken),
        .in_mret_taken     (ex_mret_taken),
        .in_fence_i_taken  (ex_fence_i_taken),

        .ls_pc            (ls_pc),
        .ls_inst          (ls_inst),
        .ls_ifu_fault     (ls_ifu_fault),
        .ls_alu_res       (ls_alu_res),
        .ls_rd_addr       (ls_rd_addr),
        .ls_pc_src        (ls_pc_src),

        .ls_reg_write_en  (ls_reg_write_en),
        .ls_wb_src        (ls_wb_src),
        .ls_rdata         (ls_rdata),
        .ls_load_fault    (load_fault),
        .ls_store_fault   (store_fault),
        .ls_is_mmio       (ls_is_mmio),

        .ls_csr_addr      (ls_csr_addr),
        .ls_csr_write_en  (ls_csr_write_en),
        .ls_csr_rdata     (ls_csr_rdata),

        .ls_ebreak_taken  (ls_ebreak_taken),
        .ls_ecall_taken   (ls_ecall_taken),
        .ls_mret_taken    (ls_mret_taken),
        .ls_fence_i_taken (ls_fence_i_taken),

        .araddr            (lsu_araddr),
        .arvalid           (lsu_arvalid),
        .arready           (lsu_arready),
        .rdata             (lsu_rdata),
        .rresp             (lsu_rresp),
        .rvalid            (lsu_rvalid),
        .rready            (lsu_rready),
        .awaddr            (lsu_awaddr),
        .awvalid           (lsu_awvalid),
        .awready           (lsu_awready),
        .wdata             (lsu_wdata),
        .wstrb             (lsu_wstrb),
        .wvalid            (lsu_wvalid),
        .wready            (lsu_wready),
        .bresp             (lsu_bresp),
        .bvalid            (lsu_bvalid),
        .bready            (lsu_bready),
        .arsize            (lsu_arsize),
        .awsize            (lsu_awsize)
    );

    wire ls_is_mcycle_csr = (ls_wb_src == `ysyx_25110285_WB_CSR) &&
                            ((ls_csr_addr == `ysyx_25110285_CSR_IDX_MCYCLE) ||
                             (ls_csr_addr == `ysyx_25110285_CSR_IDX_MCYCLEH));

    //写回
    ysyx_25110285_wbu ysyx_25110285_wbu(
        .clk             (clock),
        .rst             (reset),

        .in_valid        (ls_to_wb_valid),
        .in_ready        (ls_to_wb_ready),
        .out_valid       (wb_valid),

        .in_pc           (ls_pc),
        .in_inst         (ls_inst),
        .in_next_pc      (ls_next_pc),

        .in_wb_src       (ls_wb_src),
        .in_alu_res      (ls_alu_res),
        .in_ls_rdata     (ls_rdata),
        .in_extra_data   (ls_csr_rdata),
        .in_rd_addr      (ls_rd_addr),
        .in_reg_write_en (ls_reg_write_en && !ls_exc_taken),

        .in_ebreak_taken (ls_ebreak_taken),
        .in_is_mmio      (ls_is_mmio || ls_is_mcycle_csr),

        .wb_pc           (wb_pc),
        .wb_inst         (wb_inst),
        .wb_next_pc      (wb_next_pc),

        .wb_rd_addr      (wb_rd_addr),
        .wb_reg_write_en (wb_reg_write_en),
        .final_wb_data   (final_wb_data),

        .wb_ebreak_taken (wb_ebreak_taken),
        .wb_is_mmio      (wb_is_mmio)
    );

    //CSR
    ysyx_25110285_csr ysyx_25110285_csr(
        .clk          (clock),
        .rst          (reset),
        .csr_raddr    (ex_csr_addr),
        .csr_waddr    (ls_csr_addr),
        .csr_write_en (ls_csr_write_en),
        .exc_taken    (ls_exc_taken),
        .exc_cause    (ls_exc_cause),
        .mret_taken   (ls_mret_taken),
        .pc           (ls_pc),
        .alu_res      (ls_alu_res),
        .inst_valid   (ls_fire),
        .csr_rdata    (csr_rdata),
        .csr_mtvec    (csr_mtvec),
        .csr_mepc     (csr_mepc),
        .csr_mcause   (csr_mcause),
        .csr_mstatus  (csr_mstatus),
        .csr_mcycle   (csr_mcycle)
    );

    // ---- 寄存器堆（读口在 ID，写口在 WB）----
    ysyx_25110285_RegisterFile ysyx_25110285_rf(
        .clk        (clock),
        .rst        (reset),
        .wdata      (final_wb_data),
        .waddr      (wb_rd_addr),
        .wen        (wb_reg_write_en),
        .raddr1     (id_rs1_addr),
        .raddr2     (id_rs2_addr),
        .inst_valid (inst_done),
        .rdata1     (id_rs1_data),
        .rdata2     (id_rs2_data)

        `ifdef NPC_DPI
            , .gpr(gpr)
        `endif
    );

    // ---- Debug and Trace----
    `ifdef NPC_DPI
    reg        commit_valid_reg;
    reg [31:0] commit_pc_reg;
    reg [31:0] commit_inst_reg;
    reg [31:0] commit_dnpc_reg;
    reg        commit_ebreak_reg;
    reg        commit_mmio_reg;
    reg [31:0] commit_mcause_reg;
    reg [31:0] commit_mepc_reg;
    reg [31:0] commit_mstatus_reg;
    reg [31:0] commit_mtvec_reg;
    always @(posedge clock) begin
        if (reset) begin
            commit_valid_reg   <= 1'b0;
            commit_pc_reg      <= `ysyx_25110285_RESET_PC;
            commit_inst_reg    <= 32'b0;
            commit_dnpc_reg    <= `ysyx_25110285_RESET_PC;
            commit_ebreak_reg  <= 1'b0;
            commit_mmio_reg    <= 1'b0;
            commit_mstatus_reg <= 32'h1800;
            commit_mepc_reg    <= 32'b0;
            commit_mcause_reg  <= 32'b0;
            commit_mtvec_reg   <= 32'b0;
        end else begin
            commit_valid_reg  <= inst_done;
            commit_ebreak_reg <= inst_done && wb_ebreak_taken;
            commit_mmio_reg   <= inst_done && wb_is_mmio;
            if (inst_done) begin
                commit_pc_reg      <= wb_pc;
                commit_inst_reg    <= wb_inst;
                commit_dnpc_reg    <= wb_next_pc;
                commit_mstatus_reg <= csr_mstatus;
                commit_mtvec_reg   <= csr_mtvec;
                commit_mepc_reg    <= csr_mepc;
                commit_mcause_reg  <= csr_mcause;
            end
        end
    end

    reg        dbg_id_valid_r;
    reg        dbg_ifu_drop_resp_r;
    reg [31:0] dbg_ifu_inflight_pc_r;

    wire dbg_ex_is_load   = ex_to_ls_valid && ex_ls_re;
    wire dbg_ls_is_load   = ls_valid && (ls_inst[6:0] == `ysyx_25110285_OP_I_LOAD);
    wire dbg_ls_is_store  = ls_valid && (ls_inst[6:0] == `ysyx_25110285_OP_S);
    wire dbg_ls_is_branch = ls_valid && (ls_inst[6:0] == `ysyx_25110285_OP_B);

    wire [31:0] dbg_flush_cause =
        ls_flush ? (ls_exc_taken     ? 32'd1 :
                    ls_mret_taken    ? 32'd2 :
                    ls_fence_i_taken ? 32'd6 :
                    ls_ebreak_taken  ? 32'd7 : 32'd0) :
        ex_flush ? (ex_is_branch     ? 32'd3 :
                    ex_is_jal        ? 32'd4 :
                    ex_is_jalr       ? 32'd5 : 32'd0) : 32'd0;

    integer dbg_i;
    always @(posedge clock) begin
        if (reset) begin
            dbg_id_valid_r        <= 1'b0;
            dbg_ifu_drop_resp_r   <= 1'b0;
            dbg_ifu_inflight_pc_r <= `ysyx_25110285_RESET_PC;
        end else begin
            if (inst_done) begin
                perf_commit_inst(wb_pc, wb_inst, wb_next_pc);
            end

            `ifdef NPC_PERF
            perf_pipe_tick(
                if_to_id_valid,
                if_to_id_ready,
                ifu_arvalid,
                dbg_ifu_drop_resp_r,
                dbg_ifu_inflight_pc_r,

                dbg_id_valid_r,
                id_hazard_stall,
                raw_ex_load,
                dbg_ex_is_load,
                raw_ls_load,
                dbg_ls_is_load,
                1'b0,
                csr_hazard,
                id_to_ex_valid,
                id_to_ex_ready,

                ex_to_ls_valid,
                ex_to_ls_ready,

                ls_valid,
                ls_to_wb_valid,
                ls_to_wb_ready,
                dbg_ls_is_store,
                dbg_ls_is_branch,
                ls_pc_src,
                ls_exc_taken,

                ls_flush,
                ex_flush,
                dbg_flush_cause,

                wb_valid
            );
            `endif

            if (flush) begin
                dbg_id_valid_r <= 1'b0;
            end else if (if_to_id_ready) begin
                dbg_id_valid_r <= if_to_id_valid;
            end

            if (ifu_arvalid) begin
                if (ifu_arready) begin
                    dbg_ifu_drop_resp_r   <= flush;
                    dbg_ifu_inflight_pc_r <= ifu_araddr;
                end else if (flush) begin
                    dbg_ifu_drop_resp_r   <= 1'b0;
                end
            end else begin
                if (ifu_rvalid && ifu_rready) begin
                    dbg_ifu_drop_resp_r <= 1'b0;
                end else if (flush) begin
                    dbg_ifu_drop_resp_r <= 1'b1;
                end
            end
        end
    end

    always @(posedge clock) begin
        if (reset) begin
            dpi_sync_state(1'b0, `ysyx_25110285_RESET_PC, `ysyx_25110285_RESET_PC, 32'h1800, 32'b0, 32'b0, 32'b0);
            for (dbg_i = 0; dbg_i < 16; dbg_i = dbg_i + 1)
                dpi_sync_gpr(dbg_i, 32'b0);
        end else begin
            dpi_sync_state(commit_valid_reg, commit_pc_reg, commit_dnpc_reg, commit_mstatus_reg, commit_mtvec_reg, commit_mepc_reg, commit_mcause_reg);
            if (commit_valid_reg) begin
                trace_inst(commit_pc_reg, commit_inst_reg, commit_dnpc_reg);
                for (dbg_i = 0; dbg_i < 16; dbg_i = dbg_i + 1)
                    dpi_sync_gpr(dbg_i, (dbg_i == 0) ? 32'b0 : gpr[dbg_i]);
                if (commit_mmio_reg)   difftest_skip_mmio();
                if (commit_ebreak_reg) set_npc_state(0);
            end
        end
    end
    `endif

wire _unused_ok = &{1'b0, io_interrupt, io_master_bid, io_master_rlast, io_master_rid,
                    io_slave_awvalid, io_slave_awaddr, io_slave_awid, io_slave_awlen,
                    io_slave_awsize, io_slave_awburst, io_slave_wvalid, io_slave_wdata,
                    io_slave_wstrb, io_slave_wlast, io_slave_bready, io_slave_arvalid,
                    io_slave_araddr, io_slave_arid, io_slave_arlen, io_slave_arsize,
                    io_slave_arburst, io_slave_rready,
                    ex_is_branch, ex_is_jal, ex_is_jalr, wb_pc, wb_inst, wb_next_pc, wb_ebreak_taken,
                    wb_is_mmio, ifu_arsize, csr_mcause, csr_mstatus, lsu_rlast};
    
endmodule

/* verilator lint_off DECLFILENAME */

module ysyx_25110285_RegisterFile (

  `ifdef NPC_DPI
    output [31:0] gpr [15:0],
  `endif
  
  input clk,
  input rst,
  input [31:0] wdata,
  input [3:0] waddr,
  input wen,

  input  [3:0] raddr1,
  input  [3:0] raddr2,

  input inst_valid,

  output [31:0] rdata1,
  output [31:0] rdata2
);
  reg [31:0] rf [15:0];

  assign rdata1 = (raddr1 == 4'b0) ? 32'b0 : rf[raddr1];
  assign rdata2 = (raddr2 == 4'b0) ? 32'b0 : rf[raddr2]; 


  `ifdef NPC_DPI
      assign gpr = rf;
  `endif

  always @(posedge clk) begin
    if (!rst && wen && (waddr != 0) && inst_valid) begin
      rf[waddr] <= wdata;
    end
  end
endmodule


module ysyx_25110285_alu(
    input  [3:0]   alu_op,
    input  [31:0]  alu_in1,
    input  [31:0]  alu_in2,
    output reg [31:0]  alu_res
    //output         alu_zero
);

    wire is_sub = (alu_op == `ysyx_25110285_ALU_OP_SUB)  ||
                  (alu_op == `ysyx_25110285_ALU_OP_SLT)  ||
                  (alu_op == `ysyx_25110285_ALU_OP_SLTU);
    wire [31:0] add_b    = is_sub ? ~alu_in2 : alu_in2;
    wire [32:0] add_full = {1'b0, alu_in1} + {1'b0, add_b} + {32'b0, is_sub};
    wire [31:0] add_res  = add_full[31:0];
    wire        sltu_res = !add_full[32];
    wire        slt_res  = (alu_in1[31] != alu_in2[31]) ? alu_in1[31] : add_res[31];

    wire is_sll = (alu_op == `ysyx_25110285_ALU_OP_SLL);
    wire is_sra = (alu_op == `ysyx_25110285_ALU_OP_SRA);

    wire [31:0] rev_in;
    wire [31:0] shift_raw;
    wire [31:0] rev_out;
    genvar gi;
    generate
        for (gi = 0; gi < 32; gi = gi + 1) begin : gen_bitrev
            assign rev_in[gi]  = alu_in1[31 - gi];
            assign rev_out[gi] = shift_raw[31 - gi];
        end
    endgenerate

    wire [31:0] shift_src  = is_sll ? rev_in : alu_in1;
    wire        shift_sign = is_sra ? alu_in1[31] : 1'b0;
    wire [32:0] shift_ext  = $signed({shift_sign, shift_src}) >>> alu_in2[4:0];
    assign      shift_raw  = shift_ext[31:0];
    wire [31:0] shift_res  = is_sll ? rev_out : shift_raw;

    always@(*)begin
        case (alu_op)
            `ysyx_25110285_ALU_OP_ADD,
            `ysyx_25110285_ALU_OP_SUB : alu_res = add_res;
            `ysyx_25110285_ALU_OP_SRL,
            `ysyx_25110285_ALU_OP_SLL,
            `ysyx_25110285_ALU_OP_SRA : alu_res = shift_res;
            `ysyx_25110285_ALU_OP_SLTU: alu_res = {31'b0, sltu_res};
            `ysyx_25110285_ALU_OP_SLT : alu_res = {31'b0, slt_res};
            `ysyx_25110285_ALU_OP_XOR : alu_res = alu_in1 ^ alu_in2;
            `ysyx_25110285_ALU_OP_OR  : alu_res = alu_in1 | alu_in2;
            `ysyx_25110285_ALU_OP_AND : alu_res = alu_in1 & alu_in2;
            `ysyx_25110285_ALU_OP_LUI : alu_res = alu_in2;
            default                   : alu_res = 32'b0;
        endcase
    end

    //assign alu_zero = (alu_res == 32'b0);

    wire _unused_ok = &{1'b0, shift_ext[32]};

endmodule

module ysyx_25110285_idu(

    input  rst,
    input  clk,

    input      ifu_pred_taken,
    output reg id_pred_taken,

    //input  lsu_done,
    input  [31:0] ifu_pc,
    input  [31:0] ifu_inst,
    input  ifu_fault,
    input  in_valid,
    output in_ready,
    output out_valid,
    output [31:0] id_pc,
    output [31:0] id_inst,
    output id_ifu_fault,
    output reg ebreak_taken,

    input out_ready,
    input flush,

    input hazard_stall,

    output reg [31:0] imm,
    output reg [1:0]  alu_src1_sel,
    output reg        alu_src2_sel,
    output reg        is_branch,
    output reg        is_jal,
    output reg        is_jalr,
    output     [2:0]  branch_funct3,
    output reg        rs1_used,
    output reg        rs2_used,

    //input  [31:0] rs1_data,
    //input  [31:0] rs2_data,

    output [3:0]  rs1_addr, 
    output [3:0]  rs2_addr,
    output [3:0]  rd_addr,
    //output reg [31:0] imm,
    output reg [3:0]  alu_op,
    output reg        reg_write_en,
    //output reg [31:0] alu_in1,
    //output reg [31:0] alu_in2,
    //output reg        pc_src,
    output reg [1:0]  wb_src,         // 0: ALU, 1: PC+4, 2: MEM
    output reg        ls_write_en,
    output reg        ls_read_en,
    output reg [2:0]  ls_type,       // 0: word, 1: half, 2: byte

    output reg [3:0]  csr_addr,
    output reg        csr_write_en,

    output reg        ecall_taken,
    output reg        mret_taken,

    output reg        fence_i_taken,

    output reg        is_csrrw
);

    //localparam  IF_ID_IDLE = 1'b0;
    //localparam  IF_ID_FULL = 1'b1;
    //reg state;

    reg [31:0] if_id_inst;
    reg [31:0] if_id_pc;
    reg        if_id_ifu_fault;
    reg        id_valid_r;

    wire ready_go = !hazard_stall;
    wire pipe_en;

    assign branch_funct3 = if_id_inst[14:12];

    assign in_ready  = !rst && (!id_valid_r || (ready_go && out_ready));
    assign out_valid = id_valid_r && ready_go;
    assign pipe_en   = in_valid && in_ready;

    assign id_pc        = if_id_pc;
    assign id_inst      = if_id_inst;
    assign id_ifu_fault = if_id_ifu_fault;

    always @(posedge clk) begin
        if (rst || flush) begin
            id_valid_r <= 1'b0;
        end else if (in_ready) begin
            id_valid_r <= in_valid;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            if_id_ifu_fault <= 1'b0;
            id_pred_taken   <= 1'b0;
        end else if (pipe_en) begin
            if_id_ifu_fault <= ifu_fault;
            id_pred_taken   <= ifu_pred_taken;
        end
    end

    always @(posedge clk) begin
        if (pipe_en) begin
            if_id_pc   <= ifu_pc;
            if_id_inst <= ifu_inst;
        end
    end


    wire [6:0] opcode = if_id_inst[6:0];
    wire [6:0] funct7 = if_id_inst[31:25];
    wire [2:0] funct3 = if_id_inst[14:12];
    wire [5:0] funct6 = if_id_inst[31:26];

    assign rs1_addr = if_id_inst[18:15];
    assign rs2_addr = if_id_inst[23:20];
    assign rd_addr  = if_id_inst[10:7];

    wire [31:0] i_imm = {{20{if_id_inst[31]}},if_id_inst[31:20]};
    wire [31:0] s_imm = {{20{if_id_inst[31]}},if_id_inst[31:25],if_id_inst[11:7]};
    wire [31:0] b_imm = {{20{if_id_inst[31]}},if_id_inst[7],if_id_inst[30:25],if_id_inst[11:8],1'b0};
    wire [31:0] u_imm = {if_id_inst[31:12],12'b0};
    wire [31:0] j_imm = {{11{if_id_inst[31]}}, if_id_inst[31], if_id_inst[19:12], if_id_inst[20], if_id_inst[30:21], 1'b0};

    always @* begin

        fence_i_taken  = 1'b0;

        alu_src1_sel = `ysyx_25110285_SRC1_RS1;
        alu_src2_sel = `ysyx_25110285_SRC2_RS2;
        is_branch     = 1'b0;
        is_jal        = 1'b0;
        is_jalr       = 1'b0;
        rs1_used      = 1'b0;
        rs2_used      = 1'b0;

        imm            = 32'b0;
        alu_op         = `ysyx_25110285_ALU_OP_ADD; 
        //alu_in1        = 32'b0;
        //alu_in2        = 32'b0;
        //pc_src         = 1'b0;
        wb_src         = `ysyx_25110285_WB_ALU;
        reg_write_en   = 1'b0;
        ls_write_en   = 1'b0;
        ls_read_en    = 1'b0;
        ls_type       = 3'b0;

        csr_addr       = `ysyx_25110285_CSR_IDX_NONE;
        csr_write_en   = 1'b0;
        
        ebreak_taken   = 1'b0;
        ecall_taken    = 1'b0;
        mret_taken     = 1'b0;
        is_csrrw       = 1'b0;

        case(opcode)

            `ysyx_25110285_OP_FENCE:begin
                if(funct3 == `ysyx_25110285_F3_FENCE_I)begin
                    fence_i_taken = 1'b1;
                end
            end

            `ysyx_25110285_OP_I_IMM:begin 
                imm = i_imm;
                reg_write_en = 1'b1;
                //alu_in1 = rs1_data;
                alu_src1_sel = `ysyx_25110285_SRC1_RS1;
                alu_src2_sel = `ysyx_25110285_SRC2_IMM;
                rs1_used     = 1'b1;
                case(funct3)
                    `ysyx_25110285_F3_ADDI :begin alu_op = `ysyx_25110285_ALU_OP_ADD ;end
                    `ysyx_25110285_F3_XORI :begin alu_op = `ysyx_25110285_ALU_OP_XOR ;end
                    `ysyx_25110285_F3_ANDI :begin alu_op = `ysyx_25110285_ALU_OP_AND ;end
                    `ysyx_25110285_F3_ORI  :begin alu_op = `ysyx_25110285_ALU_OP_OR  ;end
                    `ysyx_25110285_F3_SLTI :begin alu_op = `ysyx_25110285_ALU_OP_SLT ;end
                    `ysyx_25110285_F3_SLTIU:begin alu_op = `ysyx_25110285_ALU_OP_SLTU;end
                    `ysyx_25110285_F3_SLLI:  begin imm = {27'b0, if_id_inst[24:20]}; alu_op = `ysyx_25110285_ALU_OP_SLL; end
                    `ysyx_25110285_F3_SR:case(funct6)
                        `ysyx_25110285_F6_SRAI:begin imm = {27'b0,if_id_inst[24:20]}; alu_op = `ysyx_25110285_ALU_OP_SRA;end
                        `ysyx_25110285_F6_SRLI:begin imm = {27'b0,if_id_inst[24:20]}; alu_op = `ysyx_25110285_ALU_OP_SRL;end
                        default:;
                        endcase
                    default:;
                endcase
            end
            `ysyx_25110285_OP_I_LOAD:begin
                reg_write_en = 1'b1;
                ls_read_en  = 1'b1;
                //alu_in1      = rs1_data;
                //alu_in2      = i_imm;
                alu_src1_sel = `ysyx_25110285_SRC1_RS1;
                alu_src2_sel = `ysyx_25110285_SRC2_IMM;
                imm          = i_imm;
                rs1_used     = 1'b1;
                alu_op       = `ysyx_25110285_ALU_OP_ADD;
                wb_src       = `ysyx_25110285_WB_MEM;
                case(funct3)
                    `ysyx_25110285_F3_LB : ls_type = `ysyx_25110285_MEM_TYPE_BYTE;
                    `ysyx_25110285_F3_LH : ls_type = `ysyx_25110285_MEM_TYPE_HALF;
                    `ysyx_25110285_F3_LW : ls_type = `ysyx_25110285_MEM_TYPE_WORD;
                    `ysyx_25110285_F3_LBU: ls_type = `ysyx_25110285_MEM_TYPE_BYTE_U;
                    `ysyx_25110285_F3_LHU: ls_type = `ysyx_25110285_MEM_TYPE_HALF_U;
                    default:;
                endcase
            end
            
            `ysyx_25110285_OP_I_JALR:begin 
                if (funct3 == `ysyx_25110285_F3_JALR) begin
                    reg_write_en = 1'b1;
                    //pc_src       = 1'b1;
                    //alu_in1      = rs1_data;
                    //alu_in2      = i_imm;
                    is_jalr      = 1'b1;
                    alu_src1_sel = `ysyx_25110285_SRC1_RS1;
                    alu_src2_sel = `ysyx_25110285_SRC2_IMM;
                    imm          = i_imm;
                    rs1_used     = 1'b1;
                    alu_op       = `ysyx_25110285_ALU_OP_ADD;
                    wb_src       = `ysyx_25110285_WB_PC;
                    end
            end
            `ysyx_25110285_OP_R:begin
                reg_write_en = 1'b1;
                //alu_in1      = rs1_data;
                //alu_in2      = rs2_data;
                alu_src1_sel = `ysyx_25110285_SRC1_RS1;
                alu_src2_sel = `ysyx_25110285_SRC2_RS2;
                rs1_used     = 1'b1;
                rs2_used     = 1'b1;
                case(funct3)
                    `ysyx_25110285_F3_AND :alu_op = `ysyx_25110285_ALU_OP_AND;
                    `ysyx_25110285_F3_OR  :alu_op = `ysyx_25110285_ALU_OP_OR;
                    `ysyx_25110285_F3_SLL :alu_op = `ysyx_25110285_ALU_OP_SLL;
                    `ysyx_25110285_F3_SLT :alu_op = `ysyx_25110285_ALU_OP_SLT;
                    `ysyx_25110285_F3_SLTU:alu_op = `ysyx_25110285_ALU_OP_SLTU;
                    `ysyx_25110285_F3_XOR :alu_op = `ysyx_25110285_ALU_OP_XOR;
                    `ysyx_25110285_F3_ADD_SUB:begin
                        case(funct7)
                            `ysyx_25110285_F7_ADD: alu_op = `ysyx_25110285_ALU_OP_ADD;
                            `ysyx_25110285_F7_SUB: alu_op = `ysyx_25110285_ALU_OP_SUB;
                            default:;
                        endcase
                    end 
                    `ysyx_25110285_F3_SRA_SRL:begin
                        case(funct7)
                            `ysyx_25110285_F7_SRA: alu_op = `ysyx_25110285_ALU_OP_SRA;
                            `ysyx_25110285_F7_SRL: alu_op = `ysyx_25110285_ALU_OP_SRL;
                            default:;
                        endcase
                    end
                endcase
            end
            `ysyx_25110285_OP_S:begin
                ls_write_en = 1'b1;
                //alu_in1 = rs1_data;
                //alu_in2 = s_imm;
                alu_src1_sel = `ysyx_25110285_SRC1_RS1;
                alu_src2_sel = `ysyx_25110285_SRC2_IMM;
                imm          = s_imm;
                rs1_used     = 1'b1;
                rs2_used     = 1'b1; 
                alu_op = `ysyx_25110285_ALU_OP_ADD;
                case(funct3)
                    `ysyx_25110285_F3_SB:ls_type = `ysyx_25110285_MEM_TYPE_BYTE;
                    `ysyx_25110285_F3_SH:ls_type = `ysyx_25110285_MEM_TYPE_HALF;
                    `ysyx_25110285_F3_SW:ls_type = `ysyx_25110285_MEM_TYPE_WORD;
                    default:;
                endcase
            end
            `ysyx_25110285_OP_U_LUI:begin
                reg_write_en = 1'b1;
                //alu_in1      = u_imm;
                //alu_in2      = 32'b0;
                alu_src1_sel = `ysyx_25110285_SRC1_ZERO;
                alu_src2_sel = `ysyx_25110285_SRC2_IMM;
                imm          = u_imm;
                alu_op       = `ysyx_25110285_ALU_OP_ADD;
            end
            `ysyx_25110285_OP_U_AUIPC:begin
                reg_write_en = 1'b1;
                //alu_in2      = u_imm;
                //alu_in1      = if_id_pc;
                alu_src1_sel = `ysyx_25110285_SRC1_PC;
                alu_src2_sel = `ysyx_25110285_SRC2_IMM;
                imm          = u_imm;  
                alu_op       = `ysyx_25110285_ALU_OP_ADD;
            end
            `ysyx_25110285_OP_J:begin 
                reg_write_en = 1'b1;
                //pc_src       = 1'b1;
                //alu_in1      = if_id_pc;
                //alu_in2      = j_imm;
                is_jal       = 1'b1;
                alu_src1_sel = `ysyx_25110285_SRC1_PC;
                alu_src2_sel = `ysyx_25110285_SRC2_IMM;
                imm          = j_imm;
                alu_op       = `ysyx_25110285_ALU_OP_ADD;
                wb_src       = `ysyx_25110285_WB_PC;
            end
            `ysyx_25110285_OP_B:begin
                is_branch    = 1'b1;
                rs1_used     = 1'b1;
                rs2_used     = 1'b1;
                alu_src1_sel = `ysyx_25110285_SRC1_PC;
                alu_src2_sel = `ysyx_25110285_SRC2_IMM;
                imm          = b_imm;
                alu_op       = `ysyx_25110285_ALU_OP_ADD;
            end

            `ysyx_25110285_OP_SYSEMTE:begin
                if(if_id_inst == 32'h00100073) begin //ebreak
                    ebreak_taken = 1'b1;
                end
                else if(if_id_inst == 32'h00000073) begin //ecall
                    ecall_taken  = 1'b1;
                    csr_write_en = 1'b1;
                    csr_addr     = `ysyx_25110285_CSR_IDX_MEPC;
                end
                else if(if_id_inst == 32'h30200073) begin //mret
                    mret_taken = 1'b1;
                end
                else if (funct3 == `ysyx_25110285_F3_CSRRW || funct3 == `ysyx_25110285_F3_CSRRS) begin
                    case (if_id_inst[31:20])
                        `ysyx_25110285_CSR_MCYCLE:    csr_addr = `ysyx_25110285_CSR_IDX_MCYCLE;
                        `ysyx_25110285_CSR_MCYCLEH:   csr_addr = `ysyx_25110285_CSR_IDX_MCYCLEH;
                        `ysyx_25110285_CSR_MVENDORID: csr_addr = `ysyx_25110285_CSR_IDX_MVENDORID;
                        `ysyx_25110285_CSR_MARCHID:   csr_addr = `ysyx_25110285_CSR_IDX_MARCHID;
                        `ysyx_25110285_CSR_MTVEC:     csr_addr = `ysyx_25110285_CSR_IDX_MTVEC;
                        `ysyx_25110285_CSR_MEPC:      csr_addr = `ysyx_25110285_CSR_IDX_MEPC;
                        `ysyx_25110285_CSR_MCAUSE:    csr_addr = `ysyx_25110285_CSR_IDX_MCAUSE;
                        `ysyx_25110285_CSR_MSTATUS:   csr_addr = `ysyx_25110285_CSR_IDX_MSTATUS;
                        default:                      csr_addr = `ysyx_25110285_CSR_IDX_NONE;
                    endcase
                    is_csrrw     = (funct3 == `ysyx_25110285_F3_CSRRW);
                    csr_write_en = (funct3 == `ysyx_25110285_F3_CSRRW) || (if_id_inst[19:15] != 5'b0);
                    reg_write_en = 1'b1;
                    alu_src1_sel = `ysyx_25110285_SRC1_RS1;
                    rs1_used     = 1'b1;
                    alu_op       = `ysyx_25110285_ALU_OP_OR;
                    wb_src       = `ysyx_25110285_WB_CSR;
                end
            end
            default:;
        endcase
    end
endmodule

module ysyx_25110285_exu(
    input         clk,
    input         rst,

    input         in_pred_taken,
    output reg    ex_pred_taken,
    output        ex_is_branch,
    output        ex_is_jal,
    output        ex_is_jalr,

    input         in_valid,
    output        in_ready,
    output        out_valid,
    input         out_ready,
    input         flush,

    input  [31:0] in_pc,
    input  [31:0] in_inst,
    input         in_ifu_fault,

    input  [31:0] in_rs1_data,
    input  [31:0] in_rs2_data,
    input  [31:0] in_imm,
    input  [3:0]  in_rd_addr,

    input  [3:0]  in_alu_op,
    input  [1:0]  in_alu_src1_sel,
    input         in_alu_src2_sel,

    input         in_is_branch,
    input         in_is_jal,
    input         in_is_jalr,
    input  [2:0]  in_branch_funct3,

    input         in_reg_write_en,
    input  [1:0]  in_wb_src,
    input         in_ls_read_en,
    input         in_ls_write_en,
    input  [2:0]  in_ls_type,

    input  [3:0]  in_csr_addr,
    input         in_csr_write_en,
    input         in_is_csrrw,

    input         in_ebreak_taken,
    input         in_ecall_taken,
    input         in_mret_taken,
    input         in_fence_i_taken,

    input  [31:0] csr_rdata,

    output reg [31:0] ex_pc,
    output reg [31:0] ex_inst,
    output reg        ex_ifu_fault,

    output     [31:0] ex_alu_res,
    output reg [31:0] ex_rs2_data,
    output reg [3:0]  ex_rd_addr,
    output            ex_pc_src,

    output reg        ex_reg_write_en,
    output reg [1:0]  ex_wb_src,
    output reg        ex_ls_write_en,
    output reg        ex_ls_read_en,
    output reg [2:0]  ex_ls_type,

    output reg [3:0]  ex_csr_addr,
    output reg        ex_csr_write_en,

    output reg        ex_ebreak_taken,
    output reg        ex_ecall_taken,
    output reg        ex_mret_taken,
    output reg        ex_fence_i_taken
);
    reg ex_valid_r;
    wire ready_go = 1'b1;

    assign in_ready  = !rst && (!ex_valid_r || (ready_go && out_ready));
    assign out_valid = ex_valid_r && ready_go;
    wire   pipe_en   = in_valid && in_ready; 

    //ID/EX 寄存器
    reg [31:0] ex_rs1_data_r;
    reg [31:0] ex_imm_r;
    reg [3:0]  ex_alu_op_r;
    reg [1:0]  ex_alu_src1_sel_r;
    reg        ex_alu_src2_sel_r;
    reg        ex_is_branch_r;
    reg        ex_is_jal_r;
    reg        ex_is_jalr_r;
    reg [2:0]  ex_branch_funct3_r;
    reg        ex_is_csrrw_r;

    always @(posedge clk) begin
        if(rst || flush) begin
            ex_valid_r <= 1'b0;
        end else if(in_ready) begin
            ex_valid_r <= in_valid;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            ex_ifu_fault       <= 1'b0;
            ex_is_branch_r     <= 1'b0;
            ex_is_jal_r        <= 1'b0;
            ex_is_jalr_r       <= 1'b0;

            ex_reg_write_en    <= 1'b0;
            ex_wb_src          <= `ysyx_25110285_WB_ALU;
            ex_ls_write_en     <= 1'b0;
            ex_ls_read_en      <= 1'b0;

            ex_csr_write_en    <= 1'b0;

            ex_ebreak_taken    <= 1'b0;
            ex_ecall_taken     <= 1'b0;
            ex_mret_taken      <= 1'b0;
            ex_fence_i_taken   <= 1'b0;

            ex_pred_taken      <= 1'b0;
        end else if (pipe_en) begin
            ex_ifu_fault       <= in_ifu_fault;
            ex_is_branch_r     <= in_is_branch;
            ex_is_jal_r        <= in_is_jal;
            ex_is_jalr_r       <= in_is_jalr;

            ex_reg_write_en    <= in_reg_write_en;
            ex_wb_src          <= in_wb_src;
            ex_ls_write_en     <= in_ls_write_en;
            ex_ls_read_en      <= in_ls_read_en;

            ex_csr_write_en    <= in_csr_write_en;

            ex_ebreak_taken    <= in_ebreak_taken;
            ex_ecall_taken     <= in_ecall_taken;
            ex_mret_taken      <= in_mret_taken;
            ex_fence_i_taken   <= in_fence_i_taken;

            ex_pred_taken      <= in_pred_taken;
        end
    end

    always @(posedge clk) begin
        if (pipe_en) begin
            ex_pc              <= in_pc;
            ex_inst            <= in_inst;
            ex_rs1_data_r      <= in_rs1_data;
            ex_rs2_data        <= in_rs2_data;
            ex_imm_r           <= in_imm;
            ex_rd_addr         <= in_rd_addr;

            ex_alu_op_r        <= in_alu_op;
            ex_alu_src1_sel_r  <= in_alu_src1_sel;
            ex_alu_src2_sel_r  <= in_alu_src2_sel;
            ex_branch_funct3_r <= in_branch_funct3;
            ex_ls_type         <= in_ls_type;
            ex_csr_addr        <= in_csr_addr;
            ex_is_csrrw_r      <= in_is_csrrw;
        end
    end

    wire [31:0] alu_in1 = (ex_alu_src1_sel_r == `ysyx_25110285_SRC1_PC)   ? ex_pc :
                          (ex_alu_src1_sel_r == `ysyx_25110285_SRC1_ZERO) ? 32'b0 :
                                                              ex_rs1_data_r;

    wire [31:0] alu_in2_raw = (ex_alu_src2_sel_r == `ysyx_25110285_SRC2_IMM) ? ex_imm_r : ex_rs2_data;
    wire        is_csrrw    = ex_is_csrrw_r && (ex_wb_src == `ysyx_25110285_WB_CSR);
    wire [31:0] alu_in2     = is_csrrw                             ? 32'b0     :
                              (ex_wb_src == `ysyx_25110285_WB_CSR) ? csr_rdata :
                                                                    alu_in2_raw;

    ysyx_25110285_alu alu(
        .alu_op(ex_alu_op_r),
        .alu_in1(alu_in1),
        .alu_in2(alu_in2),
        .alu_res(ex_alu_res)
    );

    wire [32:0] br_sub = {1'b0, ex_rs1_data_r} - {1'b0, ex_rs2_data};
    wire        br_eq  = (ex_rs1_data_r == ex_rs2_data);
    wire        br_ltu = br_sub[32];
    wire        br_lt  = (ex_rs1_data_r[31] != ex_rs2_data[31]) ? ex_rs1_data_r[31] : br_sub[31];

    reg branch_cond;
    always @(*) begin
        case (ex_branch_funct3_r)
            `ysyx_25110285_F3_BEQ:  branch_cond =  br_eq;
            `ysyx_25110285_F3_BNE:  branch_cond = !br_eq;
            `ysyx_25110285_F3_BLT:  branch_cond =  br_lt;
            `ysyx_25110285_F3_BGE:  branch_cond = !br_lt;
            `ysyx_25110285_F3_BLTU: branch_cond =  br_ltu;
            `ysyx_25110285_F3_BGEU: branch_cond = !br_ltu;
            default:                branch_cond = 1'b0;
        endcase
    end

    assign ex_pc_src = ex_is_jal_r || ex_is_jalr_r || (ex_is_branch_r && branch_cond);

    assign ex_is_branch = ex_is_branch_r;
    assign ex_is_jal    = ex_is_jal_r;
    assign ex_is_jalr   = ex_is_jalr_r;

    wire _unused_ok = &{1'b0, br_sub[30:0]};

endmodule

module ysyx_25110285_lsu(
    input         clk,
    input         rst,

    // ---- 标准流水握手 ----
    input         in_valid,
    output        in_ready,
    output        out_valid,    // ls_valid_r && lsu_done（可传往 WBU）
    input         out_ready,
    input         flush,
    output        ls_valid,    // ls_valid_r（给 ID 冒险检测用）

    // ---- 来自 EXU ----
    input  [31:0] in_pc,
    input  [31:0] in_pc_plus4,
    input  [31:0] in_inst,
    input         in_ifu_fault,
    input  [31:0] in_alu_res,
    input  [31:0] in_rs2_data,
    input  [3:0]  in_rd_addr,
    input         in_pc_src,

    input         in_reg_write_en,
    input  [1:0]  in_wb_src,
    input         in_ls_write_en,
    input         in_ls_read_en,
    input  [2:0]  in_ls_type,

    input  [3:0]  in_csr_addr,
    input         in_csr_write_en,
    input  [31:0] in_csr_rdata,

    input         in_ebreak_taken,
    input         in_ecall_taken,
    input         in_mret_taken,
    input         in_fence_i_taken,

    // ---- 发往 WBU ----
    output reg [31:0] ls_pc,
    output reg [31:0] ls_inst,
    output reg        ls_ifu_fault,
    output reg [31:0] ls_alu_res,
    output reg [3:0]  ls_rd_addr,
    output reg        ls_pc_src,

    output reg        ls_reg_write_en,
    output reg [1:0]  ls_wb_src,
    output reg [31:0] ls_rdata,
    output            ls_load_fault,
    output            ls_store_fault,
    output            ls_is_mmio,

    output reg [3:0]  ls_csr_addr,
    output reg        ls_csr_write_en,
    output     [31:0] ls_csr_rdata,

    output reg        ls_ebreak_taken,
    output reg        ls_ecall_taken,
    output reg        ls_mret_taken,
    output reg        ls_fence_i_taken,

    // ---- AXI4 接口 ----
    output [31:0] araddr,
    output        arvalid,
    input         arready,

    input  [31:0] rdata,
    input  [1:0]  rresp,
    input         rvalid,
    output        rready,

    output [31:0] awaddr,
    output        awvalid,
    input         awready,

    output reg [31:0] wdata,
    output reg [3:0]  wstrb,
    output        wvalid,
    input         wready,

    input  [1:0]  bresp,
    input         bvalid,
    output        bready,

    output [2:0]  arsize,
    output [2:0]  awsize
);

    // EX/LS 流水级寄存器
    reg        ls_valid_r;
    reg [31:0] ls_extra_data_r;
    reg        ls_we_r;
    reg        ls_re_r;
    reg [2:0]  ls_type_r;

    wire lsu_done;
    wire ready_go = lsu_done;

    assign ls_valid = ls_valid_r;
    assign in_ready  = !rst && (!ls_valid_r || (ready_go && out_ready));
    assign out_valid = ls_valid_r && ready_go;
    wire   pipe_en   = in_valid && in_ready;

    always @(posedge clk) begin
        if (rst || flush) begin
            ls_valid_r <= 1'b0;
        end else if (in_ready) begin
            ls_valid_r <= in_valid;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            ls_ifu_fault     <= 1'b0;
            ls_pc_src        <= 1'b0;

            ls_reg_write_en  <= 1'b0;
            ls_wb_src        <= `ysyx_25110285_WB_ALU;
            ls_we_r          <= 1'b0;
            ls_re_r          <= 1'b0;

            ls_csr_write_en  <= 1'b0;

            ls_ebreak_taken  <= 1'b0;
            ls_ecall_taken   <= 1'b0;
            ls_mret_taken    <= 1'b0;
            ls_fence_i_taken <= 1'b0;
        end else if (pipe_en) begin
            ls_ifu_fault     <= in_ifu_fault;
            ls_pc_src        <= in_pc_src;

            ls_reg_write_en  <= in_reg_write_en;
            ls_wb_src        <= in_wb_src;
            ls_we_r          <= in_ls_write_en;
            ls_re_r          <= in_ls_read_en;

            ls_csr_write_en  <= in_csr_write_en;

            ls_ebreak_taken  <= in_ebreak_taken;
            ls_ecall_taken   <= in_ecall_taken;
            ls_mret_taken    <= in_mret_taken;
            ls_fence_i_taken <= in_fence_i_taken;
        end
    end

    always @(posedge clk) begin
        if (pipe_en) begin
            ls_pc           <= in_pc;
            ls_inst         <= in_inst;
            ls_alu_res      <= in_alu_res;
            ls_extra_data_r <= (in_wb_src == `ysyx_25110285_WB_CSR) ? in_csr_rdata :
                               in_ls_write_en                      ? in_rs2_data  :
                                                                     in_pc_plus4;
            ls_rd_addr      <= in_rd_addr;
            ls_type_r       <= in_ls_type;
            ls_csr_addr     <= in_csr_addr;
        end
    end


    wire [31:0] addr     = ls_alu_res;
    wire [31:0] wdata_in = ls_extra_data_r;
    assign ls_csr_rdata  = ls_extra_data_r;
    wire [2:0] ls_type   = ls_type_r;
    wire ls_we           = ls_we_r;
    wire ls_re           = ls_re_r;
    wire exec_valid      = ls_valid_r;

`ifdef NPC_SIM
    wire ls_addr_is_normal_mem = (addr >= 32'h8000_0000) && (addr < 32'h8800_0000);
`else
    wire ls_addr_is_normal_mem =
        ((addr >= 32'h0f00_0000) && (addr < 32'h0f00_2000)) || // SRAM (8KB)
        ((addr >= 32'h2000_0000) && (addr < 32'h2000_1000)) || // MROM (4KB)
        ((addr >= 32'h3000_0000) && (addr < 32'h3100_0000)) || // FLASH (16MB)
        ((addr >= 32'h8000_0000) && (addr < 32'h8040_0000)) || // PSRAM (4MB)
        ((addr >= 32'ha000_0000) && (addr < 32'ha800_0000));   // SDRAM (128MB)
`endif
    wire ls_addr_is_mmio = !ls_addr_is_normal_mem;
    assign ls_is_mmio = (ls_re || ls_we) && ls_addr_is_mmio;


    wire [2:0] req_size = (ls_type == `ysyx_25110285_MEM_TYPE_BYTE || ls_type == `ysyx_25110285_MEM_TYPE_BYTE_U) ? 3'b000 :
                          (ls_type == `ysyx_25110285_MEM_TYPE_HALF || ls_type == `ysyx_25110285_MEM_TYPE_HALF_U) ? 3'b001 : 3'b010;

    assign arsize = req_size;
    assign awsize = req_size;

    wire [31:0] raw_rdata = rdata;

    reg [15:0] half_data;
    reg [7:0]  byte_data;
    always @(*) begin
        ls_rdata = raw_rdata;
        half_data = 16'b0;
        byte_data = 8'b0;

        case (ls_type)
            `ysyx_25110285_MEM_TYPE_WORD: ls_rdata = raw_rdata;

            `ysyx_25110285_MEM_TYPE_HALF, `ysyx_25110285_MEM_TYPE_HALF_U: begin
                half_data = addr[1] ? raw_rdata[31:16] : raw_rdata[15:0];
                ls_rdata = (ls_type == `ysyx_25110285_MEM_TYPE_HALF)
                          ? {{16{half_data[15]}}, half_data}
                          : {16'b0, half_data};
            end
            `ysyx_25110285_MEM_TYPE_BYTE, `ysyx_25110285_MEM_TYPE_BYTE_U: begin
                case (addr[1:0])
                    2'b00: byte_data = raw_rdata[7:0];
                    2'b01: byte_data = raw_rdata[15:8];
                    2'b10: byte_data = raw_rdata[23:16];
                    2'b11: byte_data = raw_rdata[31:24];
                    default: byte_data = 8'b0;
                endcase
                ls_rdata = (ls_type == `ysyx_25110285_MEM_TYPE_BYTE)
                          ? {{24{byte_data[7]}}, byte_data}
                          : {24'b0, byte_data};
            end

            default: ls_rdata = raw_rdata;
        endcase
    end

    always @(*) begin
        wstrb = 4'b0000;
        wdata = 32'd0;
        if (ls_we) begin
            case (ls_type)
                `ysyx_25110285_MEM_TYPE_WORD: begin
                    wstrb = 4'b1111;
                    wdata = wdata_in;
                end
                `ysyx_25110285_MEM_TYPE_HALF: begin
                    wstrb = (addr[1] ? 4'b1100 : 4'b0011);
                    wdata = {wdata_in[15:0], wdata_in[15:0]};
                end
                `ysyx_25110285_MEM_TYPE_BYTE: begin
                    wstrb = 4'b0001 << addr[1:0];
                    wdata = {4{wdata_in[7:0]}};
                end
                default: ;
            endcase
        end
    end

    localparam LSU_IDLE      = 3'd0;
    localparam LSU_READ_AR   = 3'd1;
    localparam LSU_READ_R    = 3'd2;
    localparam LSU_WRITE_REQ = 3'd3;
    localparam LSU_WRITE_B   = 3'd4;

    reg [2:0] lsu_state;
    reg aw_done;
    reg w_done;

    assign araddr  = addr;
    assign awaddr  = addr;

    assign arvalid = !rst && (lsu_state == LSU_READ_AR);
    assign rready  = !rst && (lsu_state == LSU_READ_R);
    assign awvalid = !rst && (lsu_state == LSU_WRITE_REQ) && !aw_done;
    assign wvalid  = !rst && (lsu_state == LSU_WRITE_REQ) && !w_done;
    assign bready  = !rst && (lsu_state == LSU_WRITE_B);

    wire aw_fire = awvalid && awready;
    wire w_fire  = wvalid && wready;
    wire b_fire  = bvalid && bready;
    wire r_fire  = rvalid && rready;
    wire ar_fire = arvalid && arready;

    assign ls_load_fault  = (lsu_state == LSU_READ_R)  && r_fire && (rresp != 2'b00);
    assign ls_store_fault = (lsu_state == LSU_WRITE_B) && b_fire && (bresp != 2'b00);

    assign lsu_done = (lsu_state == LSU_IDLE)    ? (exec_valid && !ls_re && !ls_we) :
                      (lsu_state == LSU_READ_R)  ? r_fire :
                      (lsu_state == LSU_WRITE_B) ? b_fire : 1'b0;

    always @(posedge clk) begin
        if (rst) begin
            lsu_state <= LSU_IDLE;
            aw_done   <= 1'b0;
            w_done    <= 1'b0;
        end else begin
            case (lsu_state)
                LSU_IDLE: begin
                    if (exec_valid) begin
                        if (ls_re) begin
                            lsu_state <= LSU_READ_AR;
                        end else if (ls_we) begin
                            aw_done   <= 1'b0;
                            w_done    <= 1'b0;
                            lsu_state <= LSU_WRITE_REQ;
                        end
                    end
                end
                LSU_READ_AR: begin
                    if (ar_fire) begin
                        lsu_state <= LSU_READ_R;
                    end
                end
                LSU_READ_R: begin
                    if (r_fire) begin
                        lsu_state <= LSU_IDLE;
                    end
                end
                LSU_WRITE_REQ: begin
                    if (aw_fire) begin
                        aw_done <= 1'b1;
                    end
                    if (w_fire) begin
                        w_done <= 1'b1;
                    end
                    if ((aw_done || aw_fire) && (w_done || w_fire)) begin
                        aw_done   <= 1'b0;
                        w_done    <= 1'b0;
                        lsu_state <= LSU_WRITE_B;
                    end
                end
                LSU_WRITE_B: begin
                    if (b_fire) begin
                        lsu_state <= LSU_IDLE;
                    end
                end
                default: lsu_state <= LSU_IDLE;
            endcase
        end
    end

`ifdef NPC_DPI
    always @(posedge clk) begin
        if (!rst) begin
            if (r_fire && (rresp != 2'b00))
                $display("\033[1;31m[Access Fault] LSU load error at addr = 0x%08x, rresp = %b\033[0m", addr, rresp);
            if (b_fire && (bresp != 2'b00))
                $display("\033[1;31m[Access Fault] LSU store error at addr = 0x%08x, bresp = %b\033[0m", addr, bresp);
            if ((ls_we || ls_re) && lsu_done) begin
                trace_mem(ls_we, addr, ls_we ? wdata : ls_rdata, {29'b0, ls_type});
            end
            `ifdef NPC_PERF
            perf_lsu_tick(
                {29'b0, lsu_state},
                exec_valid,
                ls_re,
                ls_we,
                r_fire,
                b_fire,
                addr
            );
            `endif
        end
    end
`endif

    wire _unused_ok = &{1'b0, rresp, bresp};

endmodule

module ysyx_25110285_wbu(
    input         clk,
    input         rst,

    input         in_valid,
    output        in_ready,
    output        out_valid, 

    // ---- 来自 LSU ----
    input  [31:0] in_pc,
    input  [31:0] in_inst,
    input  [31:0] in_next_pc,

    input  [1:0]  in_wb_src,
    input  [31:0] in_alu_res,
    input  [31:0] in_ls_rdata,
    input  [31:0] in_extra_data,
    input  [3:0]  in_rd_addr,
    input         in_reg_write_en,

    input         in_ebreak_taken,
    input         in_is_mmio,

    // ---- 发往 RF / DiffTest ----
    output reg [31:0] wb_pc,
    output reg [31:0] wb_inst,
    output reg [31:0] wb_next_pc,

    output reg [3:0]  wb_rd_addr,
    output reg        wb_reg_write_en,
    output reg [31:0] final_wb_data,

    output reg        wb_ebreak_taken,
    output reg        wb_is_mmio
);

    reg        wb_valid_r;
    reg [31:0] in_wb_data;

    assign in_ready  = !rst;          // ready_go=1 && out_ready=1
    assign out_valid = wb_valid_r;
    wire   pipe_en   = in_valid && in_ready;

    always @(*) begin
        case (in_wb_src)
            `ysyx_25110285_WB_ALU: in_wb_data = in_alu_res;
            `ysyx_25110285_WB_MEM: in_wb_data = in_ls_rdata;
            default:               in_wb_data = in_extra_data; // WB_PC (pc+4) 与 WB_CSR 共用
        endcase
    end

    always @(posedge clk) begin
        if (rst) begin
            wb_valid_r <= 1'b0;
        end else if (in_ready) begin
            wb_valid_r <= in_valid;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            wb_reg_write_en <= 1'b0;
            wb_ebreak_taken <= 1'b0;
            wb_is_mmio      <= 1'b0;
        end else if (pipe_en) begin
            wb_reg_write_en <= in_reg_write_en;
            wb_ebreak_taken <= in_ebreak_taken;
            wb_is_mmio      <= in_is_mmio;
        end
    end

    always @(posedge clk) begin
        if (pipe_en) begin
            wb_pc         <= in_pc;
            wb_inst       <= in_inst;
            wb_next_pc    <= in_next_pc;
            final_wb_data <= in_wb_data;
            wb_rd_addr    <= in_rd_addr;
        end
    end
    
endmodule

module ysyx_25110285_csr(
    input clk,
    input rst,
    input [3:0]  csr_raddr,
    input [3:0]  csr_waddr,
    input        csr_write_en,
    input        exc_taken,
    input [3:0]  exc_cause,
    input        mret_taken,
    input [31:0] pc, 
    input [31:0] alu_res,

    input inst_valid,

    output [31:0] csr_rdata,
    output [31:0] csr_mtvec,
    output [31:0] csr_mepc,
    output [31:0] csr_mcause,
    output [31:0] csr_mstatus,
    output [63:0] csr_mcycle
);

    reg [29:0] r_mtvec, r_mepc;
    reg        r_mcause_intr;
    reg [3:0]  r_mcause_code;
    reg        r_mstatus_mpie;
    reg        r_mstatus_mie;
    reg [47:0] mcycle;

    assign csr_mtvec   = {r_mtvec, 2'b00};
    assign csr_mepc    = {r_mepc,  2'b00};
    assign csr_mcause  = {r_mcause_intr, 27'b0, r_mcause_code};
    assign csr_mstatus = {19'b0, 2'b11, 3'b0, r_mstatus_mpie, 3'b0, r_mstatus_mie, 3'b0};
    assign csr_mcycle  = {16'b0, mcycle};

    // CSR 读
    assign csr_rdata =  (csr_raddr == `ysyx_25110285_CSR_IDX_MCYCLE)    ? mcycle[31:0]         :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MCYCLEH)   ? {16'b0, mcycle[47:32]} :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MVENDORID) ? 32'h79737978         :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MARCHID)   ? 32'd25110285         :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MTVEC)     ? csr_mtvec            :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MEPC)      ? csr_mepc             :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MCAUSE)    ? csr_mcause           :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MSTATUS)   ? csr_mstatus          :
                        32'b0;

    wire csr_wr_normal = !rst && inst_valid && !exc_taken && !mret_taken && csr_write_en;

    always @(posedge clk) begin
        if (csr_wr_normal && (csr_waddr == `ysyx_25110285_CSR_IDX_MTVEC)) begin
            r_mtvec <= alu_res[31:2];
        end
    end

    always @(posedge clk) begin
        if ((!rst && inst_valid && exc_taken) ||
            (csr_wr_normal && (csr_waddr == `ysyx_25110285_CSR_IDX_MEPC))) begin
            r_mepc <= exc_taken ? pc[31:2] : alu_res[31:2];
        end
    end

    // CSR 写
    always @(posedge clk) begin
        if (rst) begin
            r_mcause_intr  <= 1'b0;
            r_mcause_code  <= 4'b0;
            r_mstatus_mpie <= 1'b0;
            r_mstatus_mie  <= 1'b0;
            mcycle         <= 48'b0;
        end else begin
            mcycle <= mcycle + 48'd1;

            if (inst_valid) begin
                if (exc_taken) begin
                    r_mcause_intr  <= 1'b0;
                    r_mcause_code  <= exc_cause;
                    r_mstatus_mpie <= r_mstatus_mie;
                    r_mstatus_mie  <= 1'b0;
                end else if (mret_taken) begin
                    r_mstatus_mpie <= 1'b1;
                    r_mstatus_mie  <= r_mstatus_mpie;
                end else if (csr_write_en) begin
                    case (csr_waddr)
                        `ysyx_25110285_CSR_IDX_MCAUSE: begin
                            r_mcause_intr <= alu_res[31];
                            r_mcause_code <= alu_res[3:0];
                        end
                        `ysyx_25110285_CSR_IDX_MSTATUS: begin
                            r_mstatus_mpie <= alu_res[7];
                            r_mstatus_mie  <= alu_res[3];
                        end
                        default: ;
                    endcase
                end
            end
        end
    end

    wire _unused_ok = &{1'b0, pc[1:0]};

endmodule

module ysyx_25110285_clint (
    input         clk,
    input         rst,
    input  [63:0] mtime_in,

    input  [31:0] araddr,
    input         arvalid,
    output        arready,
    output [31:0] rdata,
    output [1:0]  rresp,
    output        rvalid,
    input         rready,

    input  [31:0] awaddr,
    input         awvalid,
    output        awready,
    input  [31:0] wdata,
    input  [3:0]  wstrb,
    input         wvalid,
    output        wready,
    output [1:0]  bresp,
    output        bvalid,
    input         bready
);
    wire _unused_ok = &{1'b0, araddr[31:3], araddr[1:0], awaddr, wdata, wstrb};

    //读通道
    reg r_pending;
    reg r_addr_hi;
    assign arready = !rst &&  !r_pending;
    assign rvalid  = !rst &&  r_pending;
    assign rresp   = 2'b00; // OKAY
    assign rdata   = r_addr_hi ? mtime_in[63:32] : mtime_in[31:0];

    always @(posedge clk) begin
        if (rst) begin
            r_pending <= 1'b0;
            r_addr_hi <= 1'b0;
        end else if (!r_pending) begin
            if (arvalid) begin
                r_pending <= 1'b1;
                r_addr_hi <= araddr[2];
            end
        end else if (rready) begin
            r_pending <= 1'b0;

        end
    end

    //写通道
    reg aw_got, w_got, b_pending;
    wire aw_fire = awvalid && awready;
    wire w_fire  = wvalid  && wready;

    always @(posedge clk) begin
        if (rst) begin
            aw_got    <= 1'b0;
            w_got     <= 1'b0;
            b_pending <= 1'b0;
        end else if (!b_pending) begin
            if ((aw_got || aw_fire) && (w_got || w_fire)) begin
                aw_got    <= 1'b0;
                w_got     <= 1'b0;
                b_pending <= 1'b1;
            end else begin
                if (aw_fire) aw_got <= 1'b1;
                if (w_fire)  w_got  <= 1'b1;
            end
        end else if (bready) begin
            b_pending <= 1'b0;
        end
    end

    assign awready = !rst && !b_pending && !aw_got;
    assign wready  = !rst && !b_pending && !w_got;
    assign bvalid  = !rst &&  b_pending;
    assign bresp   = 2'b00;

endmodule

module ysyx_25110285_icache #(
    parameter OFFSET_WIDTH = `ysyx_25110285_ICACHE_OFFSET_WIDTH, // 2: 4B(1 word), 3: 8B(2 words), 4: 16B(4 words)
    parameter INDEX_WIDTH  = `ysyx_25110285_ICACHE_INDEX_WIDTH
)(

    input fence_i_flush,

    input clk,
    input rst,

    // 上游接口 (面对 IFU，icache 是 Slave)
    input [31:0] ifu_araddr,
    input        ifu_arvalid,
    output       ifu_arready,

    output [31:0] ifu_rdata,
    output [1:0]  ifu_rresp,
    output        ifu_rvalid,
    input         ifu_rready,

    // 下游接口 (面对 axi_arbiter，icache 是 Master)
    output [31:0] mem_araddr,
    output        mem_arvalid,
    output [2:0]  mem_arsize,
    output [7:0]  mem_arlen,
    output [1:0]  mem_arburst,
    input         mem_arready,

    input [31:0] mem_rdata,
    input [1:0]  mem_rresp,
    input        mem_rvalid,
    input        mem_rlast,
    output       mem_rready
);

    localparam S_IDLE   = 2'b00;
    localparam S_MEM_AR = 2'b01;
    localparam S_MEM_R  = 2'b10;
    localparam S_RESP   = 2'b11;

    localparam TAG_WIDTH       = 32 - INDEX_WIDTH - OFFSET_WIDTH;
    localparam BLOCK_NUM       = 1 << INDEX_WIDTH;
    localparam BLOCK_BITS      = (1 << OFFSET_WIDTH) * 8;
    localparam WORDS_PER_BLOCK = 1 << (OFFSET_WIDTH - 2);
    localparam WORD_OFF_W      = (OFFSET_WIDTH > 2) ? (OFFSET_WIDTH - 2) : 1;
    localparam [7:0] BURST_LEN = WORDS_PER_BLOCK - 1;
    localparam [WORD_OFF_W - 1:0] BEAT_ONE = 1;

    // 状态机与控制/暂存寄存器
    reg [1:0]              state;
    reg                    bypass_q;
    reg                    flush_inflight_q;
    reg [31:0]             req_addr_q;
    reg [1:0]              resp_rresp_q;
    reg [1:0]              burst_rresp_q;
    reg [WORD_OFF_W - 1:0] beat_cnt;

    // Cache 存储阵列
    reg [BLOCK_BITS - 1 : 0] inst_arr [BLOCK_NUM - 1 : 0];
    reg [TAG_WIDTH  - 1 : 0] tag_arr  [BLOCK_NUM - 1 : 0];
    reg [BLOCK_NUM  - 1 : 0] valid_arr;

    // 地址切分
    wire [INDEX_WIDTH - 1 : 0] ar_idx  = ifu_araddr[OFFSET_WIDTH + INDEX_WIDTH - 1 : OFFSET_WIDTH];
    wire [TAG_WIDTH   - 1 : 0] ar_tag  = ifu_araddr[31 : OFFSET_WIDTH + INDEX_WIDTH];
    wire [INDEX_WIDTH - 1 : 0] req_idx = req_addr_q[OFFSET_WIDTH + INDEX_WIDTH - 1 : OFFSET_WIDTH];
    wire [TAG_WIDTH   - 1 : 0] req_tag = req_addr_q[31 : OFFSET_WIDTH + INDEX_WIDTH];

    wire [WORD_OFF_W - 1 : 0] req_word_off;
    wire [31:0]               block_base_addr;
    wire [31:0]               cache_rdata;

    wire cache_fill_we = !rst && (state == S_MEM_R) && mem_rvalid && mem_rready && !bypass_q;

    generate
        if (OFFSET_WIDTH > 2) begin : gen_multi_word
            assign req_word_off    = req_addr_q[OFFSET_WIDTH - 1 : 2];
            assign block_base_addr = {req_addr_q[31 : OFFSET_WIDTH], {OFFSET_WIDTH{1'b0}}};
            assign cache_rdata     = inst_arr[req_idx][{req_word_off, 5'b0} +: 32];

            always @(posedge clk) begin
                if (cache_fill_we) begin
                    inst_arr[req_idx][{beat_cnt, 5'b0} +: 32] <= mem_rdata;
                end
            end
        end else begin : gen_single_word
            assign req_word_off    = 1'b0;
            assign block_base_addr = req_addr_q;
            assign cache_rdata     = inst_arr[req_idx];

            always @(posedge clk) begin
                if (cache_fill_we) begin
                    inst_arr[req_idx] <= mem_rdata;
                end
            end
        end
    endgenerate

    // 可缓存区域与命中判断
    wire [3:0] ar_region = ifu_araddr[31:28];
    wire ar_cacheable = (ar_region == 4'h3) || // Flash
                        (ar_region == 4'h8) || (ar_region == 4'h9) || // PSRAM / riscv32e-npc 主存
                        (ar_region == 4'ha) || (ar_region == 4'hb);   // SDRAM

    wire ar_hit = ar_cacheable && valid_arr[ar_idx] && (tag_arr[ar_idx] == ar_tag);

    wire [1:0] cur_rresp    = (burst_rresp_q != 2'b00) ? burst_rresp_q : mem_rresp;
    wire       bypass_r_pass = (state == S_MEM_R) && bypass_q;

    // 对外 AXI 通道输出
    assign ifu_arready = (!rst) && (state == S_IDLE);
    assign ifu_rvalid  = (!rst) && ((state == S_RESP) || (bypass_r_pass && mem_rvalid));
    assign ifu_rresp   = bypass_r_pass ? mem_rresp : resp_rresp_q;
    assign ifu_rdata   = bypass_r_pass ? mem_rdata : cache_rdata;

    assign mem_arsize  = 3'b010;
    assign mem_araddr  = bypass_q ? req_addr_q : block_base_addr;
    assign mem_arlen   = bypass_q ? 8'd0 : BURST_LEN;
    assign mem_arburst = 2'b01; // INCR
    assign mem_arvalid = (!rst) && (state == S_MEM_AR);
    assign mem_rready  = (!rst) && (state == S_MEM_R) && (bypass_q ? ifu_rready : 1'b1);

    always @(posedge clk) begin
        if (ifu_arready && ifu_arvalid) begin
            req_addr_q <= ifu_araddr;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            state            <= S_IDLE;
            valid_arr        <= {BLOCK_NUM{1'b0}};
            bypass_q         <= 1'b0;
            flush_inflight_q <= 1'b0;
            resp_rresp_q     <= 2'b0;
            burst_rresp_q    <= 2'b0;
            beat_cnt         <= {WORD_OFF_W{1'b0}};
        end else begin
            case (state)
                S_IDLE: begin
                    if (ifu_arready && ifu_arvalid) begin
                        if (ar_hit) begin
                            state        <= S_RESP;
                            resp_rresp_q <= 2'b00;
                        end else begin
                            state         <= S_MEM_AR;
                            bypass_q      <= !ar_cacheable;
                            burst_rresp_q <= 2'b00;
                            beat_cnt      <= {WORD_OFF_W{1'b0}};
                        end
                    end
                end
                S_MEM_AR: begin
                    if (mem_arvalid && mem_arready) begin
                        state <= S_MEM_R;
                    end
                end
                S_MEM_R: begin
                    if (mem_rvalid && mem_rready) begin
                        if (bypass_q) begin
                            state            <= S_IDLE;
                            flush_inflight_q <= 1'b0;
                        end else begin
                            burst_rresp_q <= cur_rresp;

                            if (mem_rlast) begin
                                if ((cur_rresp == 2'b00) && !flush_inflight_q) begin
                                    valid_arr[req_idx] <= 1'b1;
                                    tag_arr[req_idx]   <= req_tag;
                                end else begin
                                    valid_arr[req_idx] <= 1'b0;
                                end
                                flush_inflight_q <= 1'b0;
                                resp_rresp_q     <= cur_rresp;
                                state            <= S_RESP;
                            end else begin
                                beat_cnt <= beat_cnt + BEAT_ONE;
                            end
                        end
                    end
                end
                S_RESP: begin
                    if (ifu_rvalid && ifu_rready) begin
                        state <= S_IDLE;
                    end
                end
                default: state <= S_IDLE;
            endcase
            if (fence_i_flush) begin
                valid_arr <= {BLOCK_NUM{1'b0}};
                if ((state == S_MEM_AR) ||
                    ((state == S_MEM_R) && !(mem_rvalid && mem_rready && (bypass_q || mem_rlast)))) begin
                    flush_inflight_q <= 1'b1;
                end
            end
        end
    end

    `ifdef NPC_DPI
    always @(posedge clk) begin
        if (!rst) begin
            `ifdef NPC_PERF
            perf_icache_tick(
                {30'b0, state},
                ifu_arvalid && ifu_arready,
                ifu_rvalid  && ifu_rready,
                ar_cacheable,
                ar_hit,
                ifu_araddr,
                OFFSET_WIDTH,
                INDEX_WIDTH
            );
            `endif
        end
    end
    `endif

    wire _unused_ok = &{1'b0, req_word_off};

endmodule

module ysyx_25110285_ifu(

    input clk,
    input rst,

    output [31:0] ifu_pc,
    output [31:0] ifu_inst,
    output        ifu_fault,
    output        ifu_pred_taken,

//ar读地址
    output [31:0] araddr,
    output        arvalid,
    input         arready,

//r读数据
    input [31:0]  rdata,
    input  [1:0]  rresp,
    input         rvalid,
    output        rready,

//aw写地址
    output [31:0] awaddr,
    output        awvalid,
    input         awready,

//w写数据
    output [31:0] wdata,
    output [3:0]  wstrb,
    output        wvalid,
    input         wready,

//b写响应
    input  [1:0]  bresp,
    input         bvalid,
    output        bready,

    output [2:0] arsize,
    output [2:0] awsize,

    output out_valid,
    input  out_ready,

    input flush,
    input [31:0]redirect_pc
);

    assign arsize = 3'b010; 
    assign awsize = 3'b000; 

    localparam IFU_IDLE = 1'b0;
    localparam IFU_BUSY = 1'b1;
    //localparam IFU_EXEC   = 2'b10;

    reg state;
    reg drop_resp;
    reg [31:0] pc_reg;
    //reg [31:0] inst_reg;

    assign ifu_pc = pc_reg;

    assign ifu_fault = (rresp == 2'b00) ? 1'b0 : 1'b1; 
    assign ifu_inst  = (ifu_fault == 1'b1) ? 32'h0000_0013 : rdata;

    //分支预测
    wire [6:0]  pre_opcode  = ifu_inst[6:0];
    wire        pre_is_jal  = (pre_opcode == `ysyx_25110285_OP_J);
    wire        pre_is_br   = (pre_opcode == `ysyx_25110285_OP_B);
    wire [31:0] pre_b_imm   = {{19{ifu_inst[31]}}, ifu_inst[31], ifu_inst[7], ifu_inst[30:25], ifu_inst[11:8], 1'b0};
    wire [31:0] pre_j_imm   = {{11{ifu_inst[31]}}, ifu_inst[31], ifu_inst[19:12], ifu_inst[20], ifu_inst[30:21], 1'b0};

    assign ifu_pred_taken = pre_is_jal || (pre_is_br && ifu_inst[31]); 

    wire [31:0] pc_inc      = ifu_pred_taken ? (pre_is_jal ? pre_j_imm : pre_b_imm) : 32'd4;
    wire [31:0] next_seq_pc = pc_reg + pc_inc;

    assign awaddr  = 32'b0;
    assign awvalid = 1'b0;
    assign wdata   = 32'b0;
    assign wstrb   = 4'b0;
    assign wvalid  = 1'b0;
    assign bready  = 1'b0;

    assign araddr   = pc_reg;
    assign arvalid  = !rst && (state == IFU_IDLE);
    assign rready   = !rst && (state == IFU_BUSY) && (out_ready  || drop_resp || flush);
    wire   get_inst = !rst && (state == IFU_BUSY) && rvalid;
    assign out_valid = get_inst && !drop_resp;

    always @(posedge clk) begin
        if (rst) begin
            pc_reg <= `ysyx_25110285_RESET_PC;
            //ifu_fault <= 1'b0;
            state <= IFU_IDLE;
            drop_resp <= 1'b0;
        end else begin
            case (state)
                IFU_IDLE: begin
                     if(arvalid && arready) begin
                        if (flush) begin
                            drop_resp <= 1'b1;
                            pc_reg <= redirect_pc;
                            state <= IFU_BUSY;
                        end else begin
                            drop_resp <= 1'b0;
                            state <= IFU_BUSY;
                        end 
                     end else if (flush) begin
                        drop_resp <= 1'b0;
                        pc_reg <= redirect_pc;
                        state <= IFU_IDLE;
                     end
                end
                IFU_BUSY: begin 
                    if(rvalid && rready) begin
                        if (flush) begin
                            drop_resp <= 1'b0;
                            pc_reg <= redirect_pc;
                            state <= IFU_IDLE;
                        end else if (drop_resp) begin
                            drop_resp <= 1'b0;
                            state     <= IFU_IDLE;
                        end else begin
                            pc_reg <= next_seq_pc;
                            state  <= IFU_IDLE;
                        end
                    end else if (flush) begin
                        drop_resp <= 1'b1;
                        pc_reg    <= redirect_pc;
                        state     <= IFU_BUSY;
                    end
                end
                default: begin
                    pc_reg <= 32'h2000_0000;
                    //inst_reg <= 32'h0000_0013;
                    //ifu_fault <= 1'b0;
                    state <= IFU_IDLE;
                    drop_resp <= 1'b0;
                end
            endcase
        end
    end

    `ifdef NPC_DPI
    always @(posedge clk) begin
        if (!rst) begin
            if (rvalid && rready && (rresp != 2'b00)) begin
                $display("\033[1;31m[Access Fault] IFU fetch error at pc = 0x%08x, rresp = %b\033[0m", pc_reg, rresp);
            end
            `ifdef NPC_PERF
            perf_ifu_tick(
                {31'b0, state},
                arvalid && arready,
                rvalid && rready,
                drop_resp || flush,
                rvalid,
                pc_reg
            );
            `endif
        end
    end
    `endif


    // 消除 Verilator -Wall 未使用输入告警
    wire _unused_ok = &{1'b0, rresp, awready, wready, bresp, bvalid};

endmodule

module ysyx_25110285_axi_arbiter #(
    parameter ROUND_ROBIN = 1   //1:轮询，0:优先级
)(
    input clk,
    input rst,

//MASTER 0 
    input  [31:0] m0_araddr,
    input         m0_arvalid,
    output        m0_arready,

    output [31:0] m0_radata,
    output [1:0]  m0_rresp,
    output        m0_rvalid,
    output        m0_rlast,
    input         m0_rready,

    input  [31:0] m0_awaddr,
    input         m0_awvalid,
    output        m0_awready,

    input  [31:0] m0_wdata,
    input  [3:0]  m0_wstrb,
    input         m0_wvalid,
    output        m0_wready,

    output [1:0]  m0_bresp,
    output        m0_bvalid,
    input         m0_bready,

//MASTER 1
    input  [31:0] m1_araddr,
    input         m1_arvalid,
    output        m1_arready,

    output [31:0] m1_radata,
    output [1:0]  m1_rresp,
    output        m1_rvalid,
    output        m1_rlast,
    input         m1_rready,

    input  [31:0] m1_awaddr,
    input         m1_awvalid,
    output        m1_awready,

    input  [31:0] m1_wdata,
    input  [3:0]  m1_wstrb,
    input         m1_wvalid,
    output        m1_wready,

    output [1:0]  m1_bresp,
    output        m1_bvalid,
    input         m1_bready,

//SLAVE
    output [31:0] s_araddr,
    output        s_arvalid,
    input         s_arready,

    input  [31:0] s_rdata,
    input  [1:0]  s_rresp,
    input         s_rvalid,
    input         s_rlast,
    output        s_rready,

    output [31:0] s_awaddr,
    output        s_awvalid,
    input         s_awready,

    output [31:0] s_wdata,
    output [3:0]  s_wstrb,
    output        s_wvalid,
    input         s_wready,

    input  [1:0]  s_bresp,
    input         s_bvalid,
    output        s_bready,

    output [2:0]  s_arsize,
    output [7:0]  s_arlen,
    output [1:0]  s_arburst,
    output [2:0]  s_awsize,
    input  [2:0]  m0_arsize,
    input  [7:0]  m0_arlen,
    input  [1:0]  m0_arburst,
    input  [2:0]  m0_awsize,
    input  [2:0]  m1_arsize,
    input  [7:0]  m1_arlen,
    input  [1:0]  m1_arburst,
    input  [2:0]  m1_awsize
);

    localparam ARB_IDLE = 2'b00;
    localparam ARB_M0   = 2'b01;
    localparam ARB_M1   = 2'b10;

    reg [1:0] arb_state;
    reg       lock_write; //0:读锁定，1:写锁定
    reg       last_grant; //0:上次m0，1:上次m1

    wire m0_rd_req = m0_arvalid;
    wire m0_wr_req = m0_awvalid || m0_wvalid;
    wire m0_req    = m0_rd_req  || m0_wr_req;

    wire m1_rd_req = m1_arvalid;
    wire m1_wr_req = m1_awvalid || m1_wvalid;
    wire m1_req    = m1_rd_req  || m1_wr_req;

    //m0,m1同时请求时的裁决：固定优先级选m1,轮询选 !last_grant
    wire grant_m1_on_tie = (ROUND_ROBIN == 0) ? 1'b1 : !last_grant;
    wire choose_m1 = m1_req && (!m0_req || grant_m1_on_tie);

    wire r_done = s_rvalid && s_rready && s_rlast;
    wire b_done = s_bvalid && s_bready;

    always @(posedge clk) begin
        if (rst) begin
            arb_state <= ARB_IDLE;
            lock_write <= 1'b0;
            last_grant <= 1'b0;
        end else begin
            case (arb_state)
                ARB_IDLE: begin
                    if (choose_m1) begin
                        arb_state <= ARB_M1;
                        last_grant <= 1'b1;
                        lock_write <= m1_wr_req;
                    end else if (m0_req) begin
                            arb_state <= ARB_M0;
                            last_grant <= 1'b0;
                            lock_write <= m0_wr_req;
                        end
                    end
                ARB_M0,ARB_M1:begin
                    if ((!lock_write && r_done) || (lock_write && b_done)) begin
                        arb_state <= ARB_IDLE;
                    end
                end
                default: arb_state <= ARB_IDLE;
            endcase
        end
    end

    wire sel_m0_rd = !rst && (arb_state == ARB_M0) && !lock_write;
    wire sel_m0_wr = !rst && (arb_state == ARB_M0) && lock_write;

    wire sel_m1_rd = !rst && (arb_state == ARB_M1) && !lock_write;
    wire sel_m1_wr = !rst && (arb_state == ARB_M1) && lock_write;

//ar M->S
    assign s_araddr  = sel_m1_rd ? m1_araddr : m0_araddr;
    assign s_arvalid = sel_m0_rd ? m0_arvalid :
                       sel_m1_rd ? m1_arvalid : 1'b0;
    assign m0_arready = sel_m0_rd ? s_arready : 1'b0;
    assign m1_arready = sel_m1_rd ? s_arready : 1'b0;

    assign s_arsize  = sel_m1_rd ? m1_arsize  : m0_arsize;
    assign s_arlen   = sel_m1_rd ? m1_arlen   : m0_arlen;
    assign s_arburst = sel_m1_rd ? m1_arburst : m0_arburst;

//r S->M
    assign m0_radata = s_rdata;
    assign m0_rresp  = s_rresp;
    assign m0_rvalid = sel_m0_rd ? s_rvalid : 1'b0;
    assign m0_rlast  = s_rlast;

    assign m1_radata = s_rdata;
    assign m1_rresp  = s_rresp;
    assign m1_rvalid = sel_m1_rd ? s_rvalid : 1'b0;
    assign m1_rlast  = s_rlast;

    assign s_rready  = sel_m0_rd ? m0_rready :
                       sel_m1_rd ? m1_rready : 1'b0;

//aw M->S
    assign s_awaddr  = sel_m1_wr ? m1_awaddr : m0_awaddr;
    assign s_awvalid = sel_m0_wr ? m0_awvalid :
                       sel_m1_wr ? m1_awvalid : 1'b0;
    assign m0_awready = sel_m0_wr ? s_awready : 1'b0;
    assign m1_awready = sel_m1_wr ? s_awready : 1'b0;

    assign s_awsize  = sel_m1_wr ? m1_awsize : m0_awsize;

//w M->S
    assign s_wdata   = sel_m1_wr ? m1_wdata : m0_wdata;
    assign s_wstrb   = sel_m1_wr ? m1_wstrb : m0_wstrb;
    assign s_wvalid  = sel_m0_wr ? m0_wvalid :
                       sel_m1_wr ? m1_wvalid : 1'b0;
    assign m0_wready = sel_m0_wr ? s_wready : 1'b0;
    assign m1_wready = sel_m1_wr ? s_wready : 1'b0;

//b S->M
    assign m0_bresp  = s_bresp;
    assign m0_bvalid = sel_m0_wr ? s_bvalid : 1'b0;

    assign m1_bresp  = s_bresp;
    assign m1_bvalid = sel_m1_wr ? s_bvalid : 1'b0;

    assign s_bready  = sel_m0_wr ? m0_bready :
                       sel_m1_wr ? m1_bready : 1'b0;

    `ifdef NPC_DPI
    always @(posedge clk) begin
        if (!rst) begin
            assert(!m0_awvalid && !m0_wvalid && !m0_bready);
            `ifdef NPC_PERF
            perf_arb_tick(
                {30'b0, arb_state},
                m0_req,
                m1_req,
                choose_m1
            );
            `endif
        end
    end
    `endif

endmodule

module ysyx_25110285_axi_bar #(
    parameter [31:0] CLINT_BASE = 32'h0200_0000,
    parameter [31:0] CLINT_MASK = 32'hffff_0000  // [0x0200_0000, 0x0200_ffff]
)(
    input         clk,
    input         rst,

    // ================= 上游入口 (接 u_axi_arbiter) =================
    input  [31:0] m_araddr,
    input  [2:0]  m_arsize,
    input  [7:0]  m_arlen,
    input  [1:0]  m_arburst,
    input         m_arvalid,
    output        m_arready,
    output [31:0] m_rdata,
    output [1:0]  m_rresp,
    output        m_rvalid,
    output        m_rlast,
    input         m_rready,
    input  [31:0] m_awaddr,
    input  [2:0]  m_awsize,
    input         m_awvalid,
    output        m_awready,
    input  [31:0] m_wdata,
    input  [3:0]  m_wstrb,
    input         m_wvalid,
    output        m_wready,
    output [1:0]  m_bresp,
    output        m_bvalid,
    input         m_bready,

    // ================= S0: 外部 SoC (接 io_master_*) =================
    output [31:0] s0_araddr,
    output [2:0]  s0_arsize,
    output [7:0]  s0_arlen,
    output [1:0]  s0_arburst,
    output        s0_arvalid,
    input         s0_arready,
    input  [31:0] s0_rdata,
    input  [1:0]  s0_rresp,
    input         s0_rvalid,
    input         s0_rlast,
    output        s0_rready,
    output [31:0] s0_awaddr,
    output [2:0]  s0_awsize,
    output        s0_awvalid,
    input         s0_awready,
    output [31:0] s0_wdata,
    output [3:0]  s0_wstrb,
    output        s0_wvalid,
    input         s0_wready,
    input  [1:0]  s0_bresp,
    input         s0_bvalid,
    output        s0_bready,

    // ================= S1: 核内 CLINT =================
    output [31:0] s1_araddr,
    output        s1_arvalid,
    input         s1_arready,
    input  [31:0] s1_rdata,
    input  [1:0]  s1_rresp,
    input         s1_rvalid,
    output        s1_rready,
    output [31:0] s1_awaddr,
    output        s1_awvalid,
    input         s1_awready,
    output [31:0] s1_wdata,
    output [3:0]  s1_wstrb,
    output        s1_wvalid,
    input         s1_wready,
    input  [1:0]  s1_bresp,
    input         s1_bvalid,
    output        s1_bready
);

    localparam XBAR_IDLE = 1'b0;
    localparam XBAR_BUSY = 1'b1;

    localparam SEL_SOC   = 1'b0;
    localparam SEL_CLINT = 1'b1;

    reg       state;
    reg       target_q;
    reg       lock_write;

    // 写请求仅看 m_awvalid，确保译码时 m_awaddr 有效
    wire rd_req = m_arvalid;
    wire wr_req = m_awvalid;

    wire [31:0] req_addr = wr_req ? m_awaddr : m_araddr;
    wire        hit_clint   = ((req_addr & CLINT_MASK) == CLINT_BASE);
    wire        dec_sel  = hit_clint ? SEL_CLINT : SEL_SOC;

    wire r_done = m_rvalid && m_rready && m_rlast;
    wire b_done = m_bvalid && m_bready;

    always @(posedge clk) begin
        if (rst) begin
            state      <= XBAR_IDLE;
            target_q   <= SEL_SOC;
            lock_write <= 1'b0;
        end else begin
            case (state)
                XBAR_IDLE: begin
                    if (wr_req || rd_req) begin
                        state      <= XBAR_BUSY;
                        target_q   <= dec_sel;
                        lock_write <= wr_req;
                    end
                end
                XBAR_BUSY: begin
                    if ((!lock_write && r_done) || (lock_write && b_done)) begin
                        state <= XBAR_IDLE;
                    end
                end
            endcase
        end
    end
    wire sel_s0_rd = !rst && (state == XBAR_BUSY) && !lock_write && (target_q == SEL_SOC);
    wire sel_s1_rd = !rst && (state == XBAR_BUSY) && !lock_write && (target_q == SEL_CLINT);

    wire sel_s0_wr = !rst && (state == XBAR_BUSY) &&  lock_write && (target_q == SEL_SOC);
    wire sel_s1_wr = !rst && (state == XBAR_BUSY) &&  lock_write && (target_q == SEL_CLINT);

    // 1. AR
    assign s0_araddr  = m_araddr;
    assign s0_arsize  = m_arsize;
    assign s0_arlen   = m_arlen;
    assign s0_arburst = m_arburst;
    assign s1_araddr  = m_araddr;
    assign s0_arvalid = sel_s0_rd ? m_arvalid : 1'b0;
    assign s1_arvalid = sel_s1_rd ? m_arvalid : 1'b0;
    assign m_arready  = sel_s0_rd ? s0_arready :
                        sel_s1_rd ? s1_arready : 1'b0;

    // 2. R
    assign m_rdata    = (target_q == SEL_CLINT) ? s1_rdata : s0_rdata;
    assign m_rresp    = (target_q == SEL_CLINT) ? s1_rresp : s0_rresp;
    assign m_rlast    = (target_q == SEL_CLINT) ? 1'b1     : s0_rlast;
    assign m_rvalid   = sel_s0_rd ? s0_rvalid :
                        sel_s1_rd ? s1_rvalid : 1'b0;
    assign s0_rready  = sel_s0_rd ? m_rready : 1'b0;
    assign s1_rready  = sel_s1_rd ? m_rready : 1'b0;

    // 3. AW
    assign s0_awaddr  = m_awaddr;
    assign s0_awsize  = m_awsize;
    assign s1_awaddr  = m_awaddr;
    assign s0_awvalid = sel_s0_wr ? m_awvalid : 1'b0;
    assign s1_awvalid = sel_s1_wr ? m_awvalid : 1'b0;
    assign m_awready  = sel_s0_wr ? s0_awready :
                        sel_s1_wr ? s1_awready : 1'b0;

    // 4. W
    assign s0_wdata   = m_wdata;  assign s0_wstrb = m_wstrb;
    assign s1_wdata   = m_wdata;  assign s1_wstrb = m_wstrb;
    assign s0_wvalid  = sel_s0_wr ? m_wvalid : 1'b0;
    assign s1_wvalid  = sel_s1_wr ? m_wvalid : 1'b0;
    assign m_wready   = sel_s0_wr ? s0_wready :
                        sel_s1_wr ? s1_wready : 1'b0;

    // 5. B
    assign m_bresp    = (target_q == SEL_CLINT) ? s1_bresp : s0_bresp;
    assign m_bvalid   = sel_s0_wr ? s0_bvalid :
                        sel_s1_wr ? s1_bvalid : 1'b0;
    assign s0_bready  = sel_s0_wr ? m_bready : 1'b0;
    assign s1_bready  = sel_s1_wr ? m_bready : 1'b0;

endmodule

/* verilator lint_on DECLFILENAME */
