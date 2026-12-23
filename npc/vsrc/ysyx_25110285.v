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
    wire lsu_done;
    wire inst_done;

    // ---- IF 级信号 (IFU -> IDU) ----
    wire [31:0] ifu_pc;
    wire [31:0] ifu_inst;
    wire        ifu_fault;
    wire        if_to_id_valid;
    wire        if_to_id_ready;

    // ---- ID/后端信号 (IDU -> 后端) ----
    wire        id_valid;
    wire [31:0] id_pc;
    wire [31:0] id_inst;
    wire        id_ifu_fault;
    wire        ebreak_taken;
    wire        fence_i_taken;

    assign inst_done = id_valid && lsu_done;

    `ifndef SYNTHESIS
        wire [31:0] gpr [15:0];
    `endif

    wire [2:0] ifu_arsize, ifu_awsize;
    wire [2:0] lsu_arsize, lsu_awsize;
    wire [2:0] s_arsize, s_awsize;

    //reg  [31:0] pc_reg;
    wire [3:0]  rs1_addr, rs2_addr, rd_addr;
    wire [31:0] rs1_data, rs2_data; //imm;
    wire [31:0] alu_in1, alu_in2, alu_res;
    wire [3:0]  alu_op;
    wire        reg_write_en;
    wire        pc_src; //1 跳转 , 0 PC+4
    wire [1:0]  wb_src; //1 写回 PC+4 , 0 写回 ALU 结果

    wire [11:0] csr_addr;
    wire        csr_write_en;

    wire        ecall_taken;
    wire        mret_taken;
    wire [2:0]  csr_funct3;

    wire load_fault, store_fault;
    wire exc_taken = id_ifu_fault || load_fault || store_fault || ecall_taken;
    wire [31:0] exc_cause = id_ifu_fault ? 32'd1    :
                            ecall_taken  ? 32'd11 :
                            load_fault   ? 32'd5  : 32'd7;

    wire        mem_we;
    wire [2:0]  mem_type; //0:word, 1:half, 2:byte
    wire        mem_re;

    // ----PC logic (后端提交级)----
    wire [31:0] pc_plus4    = id_pc + 4;
    wire [31:0] jalr_target = alu_res & 32'hfffffffe;
    wire [31:0] commit_next_pc = exc_taken  ? csr_mtvec :
                                 mret_taken ? csr_mepc  :
                                 pc_src     ? jalr_target :
                                              pc_plus4;
    wire        flush       = inst_done && (exc_taken || mret_taken || pc_src || fence_i_taken);
    wire [31:0] redirect_pc = commit_next_pc;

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

    icache #(
        .OFFSET_WIDTH(`ICACHE_OFFSET_WIDTH),
        .INDEX_WIDTH (`ICACHE_INDEX_WIDTH)
    ) ysyx_25110285_icache (

        .fence_i_flush(inst_done && fence_i_taken),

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

    axi_arbiter ysyx_25110285_axi_arbiter (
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

    axi_bar ysyx_25110285_xbar (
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

    clint ysyx_25110285_clint (
    .clk(clock),
    .rst(reset),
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

    // ---- 指令获取 (IFU) ----
    ifu ysyx_25110285_ifu(
        .clk            (clock),
        .rst            (reset),
        .ifu_pc         (ifu_pc),
        .ifu_inst       (ifu_inst),
        .ifu_fault      (ifu_fault),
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

        .in_valid (if_to_id_valid),
        .in_ready (if_to_id_ready),
        .flush          (flush),
        .redirect_pc    (redirect_pc)
    );

    // ---- 译码 (IDU) ----
    idu ysyx_25110285_idu(
        .rst            (reset),
        .clk            (clock),

        .in_valid       (if_to_id_valid),
        .in_ready       (if_to_id_ready),
        .out_valid      (id_valid),
        .out_ready      (lsu_done),
        .flush          (flush),

        .ifu_pc         (ifu_pc),
        .ifu_inst       (ifu_inst),
        .ifu_fault      (ifu_fault),
        .in_if_id_valid (in_if_id_valid),
        .in_if_id_ready (in_if_id_ready),
        .id_valid       (id_valid),
        .id_pc          (id_pc),
        .id_inst        (id_inst),
        .id_ifu_fault   (id_ifu_fault),
        .ebreak_taken   (ebreak_taken),

        .fence_i_taken  (fence_i_taken),
        .rs1_data       (rs1_data),
        .rs2_data       (rs2_data),
        .rs1_addr       (rs1_addr),
        .rs2_addr       (rs2_addr),
        .rd_addr        (rd_addr),
        //.imm(imm),
        .alu_op         (alu_op),
        .reg_write_en   (reg_write_en),
        .alu_in1        (alu_in1),
        .alu_in2        (alu_in2),
        .pc_src         (pc_src),
        .wb_src         (wb_src),
        .mem_write_en   (mem_we),
        .mem_read_en    (mem_re),
        .mem_type       (mem_type),
        .csr_addr       (csr_addr),
        .csr_write_en   (csr_write_en),
        .ecall_taken    (ecall_taken),
        .mret_taken     (mret_taken),
        .csr_funct3     (csr_funct3)
    );


    // ---- ALU in2 覆盖(CSR 指令时用 csr_rdata 代替) ----
    wire is_csrrw = (csr_funct3 == `F3_CSRRW) && (wb_src == `WB_CSR);
    wire [31:0] alu_in2_actual = is_csrrw ? 32'b0: (wb_src == `WB_CSR) ? csr_rdata : alu_in2;

    // ---- 执行 (ALU) ----
    alu ysyx_25110285_alu(
        .alu_in1(alu_in1),
        .alu_in2(alu_in2_actual),
        .alu_op(alu_op),
        .alu_res(alu_res)
    );
 
    wire [31:0] mem_rdata;
    lsu ysyx_25110285_lsu(
        .clk        (clock),
        .rst        (reset),
        .addr       (alu_res),
        .wdata_in   (rs2_data),
        .mem_type   (mem_type),
        .mem_we     (mem_we),
        .mem_re     (mem_re),
        .exec_valid (id_valid),
        .lsu_done   (lsu_done),
        .mem_rdata  (mem_rdata),
        .araddr     (lsu_araddr),
        .arvalid    (lsu_arvalid),
        .arready    (lsu_arready),
        .rdata      (lsu_rdata),
        .rresp      (lsu_rresp),
        .rvalid     (lsu_rvalid),
        .rready     (lsu_rready),
        .awaddr     (lsu_awaddr),
        .awvalid    (lsu_awvalid),
        .awready    (lsu_awready),
        .wdata      (lsu_wdata),
        .wstrb      (lsu_wstrb),
        .wvalid     (lsu_wvalid),
        .wready     (lsu_wready),
        .bresp      (lsu_bresp),
        .bvalid     (lsu_bvalid),
        .bready     (lsu_bready),
        .arsize     (lsu_arsize),
        .awsize     (lsu_awsize),
        .load_fault (load_fault),
        .store_fault(store_fault)
    );

    // ---- CSR ----
    wire [31:0] csr_rdata;
    wire [31:0] csr_mtvec, csr_mepc, csr_mcause, csr_mstatus;

    csr ysyx_25110285_csr(
        .clk(clock),
        .rst(reset),
        .csr_addr(csr_addr),
        .csr_write_en(csr_write_en),
        .exc_taken(exc_taken),
        .exc_cause(exc_cause),
        .mret_taken(mret_taken),
        .pc(id_pc),
        .alu_res(alu_res),

        .inst_valid(inst_done),

        .csr_rdata(csr_rdata),
        .csr_mtvec(csr_mtvec),
        .csr_mepc(csr_mepc),
        .csr_mcause(csr_mcause),
        .csr_mstatus(csr_mstatus)

    );

    // ---- 写回 (WBU) ----
    wire [31:0] final_wb_data;
    wbu ysyx_25110285_wbu(
        .wb_src(wb_src),
        .alu_res(alu_res),
        .pc_plus4(pc_plus4),
        .mem_rdata(mem_rdata),
        .csr_rdata(csr_rdata),
        .final_wb_data(final_wb_data)
    );

    RegisterFile ysyx_25110285_rf(
        .clk(clock),
        .rst(reset),
        .wdata(final_wb_data),
        .waddr(rd_addr),
        .wen(reg_write_en && !exc_taken),
        .raddr1(rs1_addr ),
        .raddr2(rs2_addr),

        .inst_valid(inst_done),

        .rdata1(rs1_data),
        .rdata2(rs2_data),

        `ifndef SYNTHESIS
            .gpr(gpr)
        `endif
    );

    // ---- Debug and Trace ----
reg commit_valid_reg;
reg [31:0] commit_dnpc_reg;
always @(posedge clock) begin
    if (reset) begin
        commit_valid_reg <= 1'b0;
        commit_dnpc_reg  <= `RESET_PC;
    end else begin
        commit_valid_reg <= inst_done;
        if (inst_done) commit_dnpc_reg <= commit_next_pc;
    end
end

`ifndef SYNTHESIS
integer dbg_i;
always @(posedge clock) begin
    if (!reset && inst_done) begin
        if (ebreak_taken) set_npc_state(0);
        trace_inst(id_pc, id_inst, commit_next_pc);
    end
end

always @(negedge clock) begin
    if (reset) begin
        dpi_sync_state(1'b0, `RESET_PC, 32'h1800, 32'b0, 32'b0, 32'b0);
        for (dbg_i = 0; dbg_i < 16; dbg_i = dbg_i + 1)
            dpi_sync_gpr(dbg_i, 32'b0);
    end else begin
        dpi_sync_state(commit_valid_reg, commit_dnpc_reg, csr_mstatus, csr_mtvec, csr_mepc, csr_mcause);
        if (commit_valid_reg) begin
            for (dbg_i = 0; dbg_i < 16; dbg_i = dbg_i + 1)
                dpi_sync_gpr(dbg_i, gpr[dbg_i]);
        end
    end
end
`endif

wire _unused_ok = &{1'b0, io_interrupt, io_master_bid, io_master_rlast, io_master_rid,
                    io_slave_awvalid, io_slave_awaddr, io_slave_awid, io_slave_awlen,
                    io_slave_awsize, io_slave_awburst, io_slave_wvalid, io_slave_wdata,
                    io_slave_wstrb, io_slave_wlast, io_slave_bready, io_slave_arvalid,
                    io_slave_araddr, io_slave_arid, io_slave_arlen, io_slave_arsize,
                    io_slave_arburst, io_slave_rready};
    
endmodule
