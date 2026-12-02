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

    wire exec_valid;
    wire lsu_done;
    wire inst_done = exec_valid && lsu_done;

    wire [31:0] pc;
    wire [31:0] inst;
    wire [31:0] next_pc;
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

    wire        mem_we;
    wire [2:0]  mem_type; //0:word, 1:half, 2:byte
    wire        mem_re;
    //wire        alu_zero;

    // ----PC logic----
    wire [31:0] pc_plus4    = pc + 4;
    wire [31:0] jalr_target = alu_res & 32'hfffffffe;

    //wire [31:0] rom_inst;
    //wire [31:0] ifu_addr;

    //wire        rom_addr_valid;
    //wire        rom_addr_ready;
    //wire        rom_inst_valid;
    //wire        rom_inst_ready;

    //wire        ifu_valid;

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
    // ---- LSU <-> u_dsram AXI4-Lite 总线连线 ----
    wire [31:0] lsu_araddr;
    wire        lsu_arvalid;
    wire        lsu_arready;
    wire [31:0] lsu_rdata;
    wire [1:0]  lsu_rresp;
    wire        lsu_rvalid;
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
/*
    sram #(
        .READ_ONLY(1),
        .LFSR_INIT(4'b0001)
    ) u_isram (
        .clk     (clk),
        .rst     (rst),
        .araddr  (ifu_araddr),
        .arvalid (ifu_arvalid),
        .arready (ifu_arready),
        .rdata   (ifu_rdata),
        .rresp   (ifu_rresp),
        .rvalid  (ifu_rvalid),
        .rready  (ifu_rready),
        .awaddr  (ifu_awaddr),
        .awvalid (ifu_awvalid),
        .awready (ifu_awready),
        .wdata   (ifu_wdata),
        .wstrb   (ifu_wstrb),
        .wvalid  (ifu_wvalid),
        .wready  (ifu_wready),
        .bresp   (ifu_bresp),
        .bvalid  (ifu_bvalid),
        .bready  (ifu_bready)
    );
*/
/*
    sram #(
        .READ_ONLY(0),
        .LFSR_INIT(4'b0001)
    ) u_dsram (
        .clk     (clk),
        .rst     (rst),
        .araddr  (lsu_araddr),
        .arvalid (lsu_arvalid),
        .arready (lsu_arready),
        .rdata   (lsu_rdata),
        .rresp   (lsu_rresp),
        .rvalid  (lsu_rvalid),
        .rready  (lsu_rready),
        .awaddr  (lsu_awaddr),
        .awvalid (lsu_awvalid),
        .awready (lsu_awready),
        .wdata   (lsu_wdata),
        .wstrb   (lsu_wstrb),
        .wvalid  (lsu_wvalid),
        .wready  (lsu_wready),
        .bresp   (lsu_bresp),
        .bvalid  (lsu_bvalid),
        .bready  (lsu_bready)
    );
*/
    wire [31:0] s_araddr;
    wire        s_arvalid;
    wire        s_arready;
    wire [31:0] s_rdata;
    wire [1:0]  s_rresp;    
    wire        s_rvalid;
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

    // ---- Xbar 下游 4 组 AXI4-Lite 连线 ----
    wire [31:0] s0_araddr, s0_rdata, s0_awaddr, s0_wdata;
    wire [3:0]  s0_wstrb;  wire [1:0] s0_rresp, s0_bresp;
    wire s0_arvalid, s0_arready, s0_rvalid, s0_rready;
    wire s0_awvalid, s0_awready, s0_wvalid, s0_wready, s0_bvalid, s0_bready;

    wire [31:0] s1_araddr, s1_rdata, s1_awaddr, s1_wdata;
    wire [3:0]  s1_wstrb;  wire [1:0] s1_rresp, s1_bresp;
    wire s1_arvalid, s1_arready, s1_rvalid, s1_rready;
    wire s1_awvalid, s1_awready, s1_wvalid, s1_wready, s1_bvalid, s1_bready;

    wire [31:0] s2_araddr, s2_rdata, s2_awaddr, s2_wdata;
    wire [3:0]  s2_wstrb;  wire [1:0] s2_rresp, s2_bresp;
    wire s2_arvalid, s2_arready, s2_rvalid, s2_rready;
    wire s2_awvalid, s2_awready, s2_wvalid, s2_wready, s2_bvalid, s2_bready;

    wire [31:0] se_araddr, se_rdata, se_awaddr, se_wdata;
    wire [3:0]  se_wstrb;  wire [1:0] se_rresp, se_bresp;
    wire se_arvalid, se_arready, se_rvalid, se_rready;
    wire se_awvalid, se_awready, se_wvalid, se_wready, se_bvalid, se_bready;

    axi_arbiter u_axi_arbiter (
        .clk     (clock),
        .rst     (reset),
        .m0_araddr  (ifu_araddr),
        .m0_arvalid (ifu_arvalid),
        .m0_arready (ifu_arready),
        .m0_radata  (ifu_rdata),
        .m0_rresp   (ifu_rresp),
        .m0_rvalid  (ifu_rvalid),
        .m0_rready  (ifu_rready),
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
        .m0_arsize  (ifu_arsize),
        .m0_awsize  (ifu_awsize),

        .m1_araddr  (lsu_araddr),
        .m1_arvalid (lsu_arvalid),
        .m1_arready (lsu_arready),
        .m1_radata  (lsu_rdata),
        .m1_rresp   (lsu_rresp),
        .m1_rvalid  (lsu_rvalid),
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
        .m1_awsize  (lsu_awsize),

        .s_araddr  (s_araddr),
        .s_arvalid (s_arvalid),
        .s_arready (s_arready), 
        .s_rdata   (s_rdata),
        .s_rresp   (s_rresp),
        .s_rvalid  (s_rvalid),
        .s_rready  (s_rready),
        .s_awaddr  (s_awaddr),
        .s_awvalid (s_awvalid),
        .s_awready (s_awready),
        .s_wdata   (s_wdata),
        .s_wstrb   (s_wstrb),
        .s_wvalid  (s_wvalid),
        .s_wready  (s_wready),
        .s_bresp   (s_bresp),
        .s_bvalid  (s_bvalid),
        .s_bready  (s_bready),
        .s_arsize  (s_arsize),
        .s_awsize  (s_awsize)
    );

    wire [31:0] clint_araddr, clint_rdata, clint_awaddr, clint_wdata;
    wire [3:0]  clint_wstrb; 
    wire [1:0]  clint_rresp, clint_bresp;
    wire        clint_arvalid, clint_arready, clint_rvalid, clint_rready;
    wire        clint_awvalid, clint_awready, clint_wvalid, clint_wready, clint_bvalid, clint_bready;

axi_bar u_xbar (
    .clk        (clock),
    .rst        (reset),
    // 上游接 u_axi_arbiter
    .m_araddr   (s_araddr),  .m_arsize   (s_arsize),  .m_arvalid  (s_arvalid),  .m_arready  (s_arready),
    .m_rdata    (s_rdata),   .m_rresp    (s_rresp),   .m_rvalid   (s_rvalid),   .m_rready   (s_rready),
    .m_awaddr   (s_awaddr),  .m_awsize   (s_awsize),  .m_awvalid  (s_awvalid),  .m_awready  (s_awready),
    .m_wdata    (s_wdata),   .m_wstrb    (s_wstrb),   .m_wvalid   (s_wvalid),   .m_wready   (s_wready),
    .m_bresp    (s_bresp),   .m_bvalid   (s_bvalid),   .m_bready   (s_bready),

    // S0 -> 直接接顶层 io_master_* (去往 ysyxSoC)
    .s0_araddr  (io_master_araddr),  .s0_arsize  (io_master_arsize),
    .s0_arvalid (io_master_arvalid), .s0_arready (io_master_arready),
    .s0_rdata   (io_master_rdata),   .s0_rresp   (io_master_rresp),
    .s0_rvalid  (io_master_rvalid),  .s0_rready  (io_master_rready),
    .s0_awaddr  (io_master_awaddr),  .s0_awsize  (io_master_awsize),
    .s0_awvalid (io_master_awvalid), .s0_awready (io_master_awready),
    .s0_wdata   (io_master_wdata),   .s0_wstrb   (io_master_wstrb),
    .s0_wvalid  (io_master_wvalid),  .s0_wready  (io_master_wready),
    .s0_bresp   (io_master_bresp),   .s0_bvalid  (io_master_bvalid),  .s0_bready  (io_master_bready),

    // S1 -> 核内 CLINT
    .s1_araddr  (clint_araddr),  .s1_arvalid (clint_arvalid), .s1_arready (clint_arready),
    .s1_rdata   (clint_rdata),   .s1_rresp   (clint_rresp),   .s1_rvalid  (clint_rvalid),  .s1_rready (clint_rready),
    .s1_awaddr  (clint_awaddr),  .s1_awvalid (clint_awvalid), .s1_awready (clint_awready),
    .s1_wdata   (clint_wdata),   .s1_wstrb   (clint_wstrb),   .s1_wvalid  (clint_wvalid),  .s1_wready (clint_wready),
    .s1_bresp   (clint_bresp),   .s1_bvalid  (clint_bvalid),  .s1_bready  (clint_bready)
);

    // 补齐 AXI4 扩展常量信号
    assign io_master_arid    = 4'd0;
    assign io_master_arlen   = 8'd0;
    assign io_master_arburst = 2'b01; // INCR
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

    clint u_clint (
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
    ifu my_ifu(
        .clk         (clock),
        .rst         (reset),
        .pc_src      (pc_src),
        .jalr_target (jalr_target),
        .ecall_taken (ecall_taken),
        .mret_taken  (mret_taken),
        .csr_mtvec   (csr_mtvec),
        .csr_mepc    (csr_mepc),
        .inst_done   (inst_done),
        .pc          (pc),
        .ifu_inst    (inst),
        .next_pc     (next_pc),
        .exec_valid  (exec_valid),
        .araddr      (ifu_araddr),
        .arvalid     (ifu_arvalid),
        .arready     (ifu_arready),
        .rdata       (ifu_rdata),
        .rresp       (ifu_rresp),
        .rvalid      (ifu_rvalid),
        .rready      (ifu_rready),
        .awaddr      (ifu_awaddr),
        .awvalid     (ifu_awvalid),
        .awready     (ifu_awready),
        .wdata       (ifu_wdata),
        .wstrb       (ifu_wstrb),
        .wvalid      (ifu_wvalid),
        .wready      (ifu_wready),
        .bresp       (ifu_bresp),
        .bvalid      (ifu_bvalid),
        .bready      (ifu_bready),
        .arsize      (ifu_arsize),
        .awsize      (ifu_awsize)
    //    .intr_taken  (intr_taken),
    //    .intr_epc    (intr_epc)
    );

    // ---- 译码 (IDU) ----
    idu my_idu(
        .inst(inst),
        .rs1_data(rs1_data),
        .rs2_data(rs2_data),
        .pc(pc),
        .rs1_addr(rs1_addr),
        .rs2_addr(rs2_addr),
        .rd_addr(rd_addr),
        //.imm(imm),
        .alu_op(alu_op),
        .reg_write_en(reg_write_en),
        .alu_in1(alu_in1),
        .alu_in2(alu_in2),
        .pc_src(pc_src),
        .wb_src(wb_src),
        .mem_write_en(mem_we),
        .mem_read_en(mem_re),
        .mem_type(mem_type),
        .csr_addr(csr_addr),
        .csr_write_en(csr_write_en),
        .ecall_taken(ecall_taken),
        .mret_taken(mret_taken),
        .csr_funct3(csr_funct3)
    );



    // ---- ALU in2 覆盖(CSR 指令时用 csr_rdata 代替) ----
    wire is_csrrw = (csr_funct3 == `F3_CSRRW) && (wb_src == `WB_CSR);
    wire [31:0] alu_in2_actual = is_csrrw ? 32'b0: (wb_src == `WB_CSR) ? csr_rdata : alu_in2;

    // ---- 执行 (ALU) ----
    alu my_alu(
        .alu_in1(alu_in1),
        .alu_in2(alu_in2_actual),
        .alu_op(alu_op),
        .alu_res(alu_res)
        //.alu_zero(alu_zero)
    );
 
    wire [31:0] mem_rdata;
    lsu my_lsu(
        .clk        (clock),
        .rst        (reset),
        .addr       (alu_res),
        .wdata_in   (rs2_data),
        .mem_type   (mem_type),
        .mem_we     (mem_we),
        .mem_re     (mem_re),
        .exec_valid (exec_valid),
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
        .awsize     (lsu_awsize)
    );

    // ---- CSR ----
    wire [31:0] csr_rdata;
    wire [31:0] csr_mtvec, csr_mepc, csr_mcause, csr_mstatus;
    //wire [2:0]  csr_funct3 = inst[14:12];
    //wire [31:0] csr_src    = csr_funct3[2] ? {27'b0, inst[19:15]} : rs1_data;
    //wire [31:0] csr_wdata  =
    //(csr_funct3 == `F3_CSRRW || csr_funct3 == `F3_CSRRWI) ? csr_src :
    //(csr_funct3 == `F3_CSRRS || csr_funct3 == `F3_CSRRSI) ? (csr_rdata | csr_src) :
    //                                                         (csr_rdata & ~csr_src); 
    csr my_csr(
        .clk(clock),
        .rst(reset),
        .csr_addr(csr_addr),
        .csr_write_en(csr_write_en),
        .ecall_taken(ecall_taken),
        .mret_taken(mret_taken),
        .pc(pc),
        .alu_res(alu_res),

        .inst_valid(inst_done),

        .csr_rdata(csr_rdata),
        .csr_mtvec(csr_mtvec),
        .csr_mepc(csr_mepc),
        .csr_mcause(csr_mcause),
        .csr_mstatus(csr_mstatus)

        //.timer_irg(timer_irq),
        //.intr_epc(intr_epc),
        //.intr_taken(intr_taken)
    );

    // ---- 写回 (WBU) ----
    wire [31:0] final_wb_data;
    wbu my_wbu(
        .wb_src(wb_src),
        .alu_res(alu_res),
        .pc_plus4(pc_plus4),
        .mem_rdata(mem_rdata),
        .csr_rdata(csr_rdata),
        .final_wb_data(final_wb_data)
    );

    RegisterFile my_rf(
        .clk(clock),
        .rst(reset),
        .wdata(final_wb_data),
        .waddr(rd_addr),
        .wen(reg_write_en),
        .raddr1(rs1_addr),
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
always @(posedge clock) begin
    if (reset) commit_valid_reg <= 1'b0;
    else       commit_valid_reg <= inst_done;
end

`ifndef SYNTHESIS
integer dbg_i;
always @(posedge clock) begin
    if (!reset && inst_done) begin
        trace_inst(pc, inst, next_pc);
    end
end

always @(negedge clock) begin
    if (reset) begin
        dpi_sync_state(1'b0, 32'h2000_0000, 32'h1800, 32'b0, 32'b0, 32'b0);
        for (dbg_i = 0; dbg_i < 16; dbg_i = dbg_i + 1)
            dpi_sync_gpr(dbg_i, 32'b0);
    end else begin
        dpi_sync_state(commit_valid_reg, pc, csr_mstatus, csr_mtvec, csr_mepc, csr_mcause);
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
