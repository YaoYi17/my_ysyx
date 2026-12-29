`include "defines.v"
`include "dpi.vh"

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
