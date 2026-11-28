`include "defines.v"
`include "dpi.vh"

module top(
    input clk,
    input rst,
    output [31:0] pc,
    output pc_src_debug,

    output [31:0] inst,
    output [31:0] next_pc,

    output [31:0] rs1_data_debug,

    `ifndef SYNTHESIS
        output [31:0] a0_debug, // 添加 a0 调试输出
    `endif

    output [31:0] csr_mtvec_diff,
    output [31:0] csr_mepc_diff,
    output [31:0] csr_mcause_diff,
    output [31:0] csr_mstatus_diff,

    `ifndef SYNTHESIS
        output [31:0] gpr [15:0],
    `endif 

    output commit_valid

);

    wire exec_valid;
    wire lsu_done;
    wire inst_done = exec_valid && lsu_done;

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
    
    axi_arbiter u_axi_arbiter (
        .clk     (clk),
        .rst     (rst),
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
        .s_bready  (s_bready)
    );

    sram #(
        .READ_ONLY(0),
        .LFSR_INIT(4'b0001)
    ) u_sram (
        .clk     (clk),
        .rst     (rst),
        .araddr  (s_araddr),
        .arvalid (s_arvalid),
        .arready (s_arready),
        .rdata   (s_rdata),
        .rresp   (s_rresp),
        .rvalid  (s_rvalid),
        .rready  (s_rready),
        .awaddr  (s_awaddr),
        .awvalid (s_awvalid),
        .awready (s_awready),
        .wdata   (s_wdata),
        .wstrb   (s_wstrb),
        .wvalid  (s_wvalid),
        .wready  (s_wready),
        .bresp   (s_bresp),
        .bvalid  (s_bvalid),
        .bready  (s_bready)
    );

    ifu my_ifu(
        .clk         (clk),
        .rst         (rst),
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
        .bready      (ifu_bready)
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
        .clk        (clk),
        .rst        (rst),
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
        .bready     (lsu_bready)
    );

    // ---- CSR ----
    wire [31:0] csr_rdata;
    wire [31:0] csr_mtvec, csr_mepc, csr_mcause, csr_mstatus;
    csr my_csr(
        .clk(clk),
        .rst(rst),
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
        .clk(clk),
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
    assign pc_src_debug = pc_src;
    assign rs1_data_debug = rs1_data;

        `ifndef SYNTHESIS
            assign a0_debug = gpr[10]; // a0 
        `endif

    assign csr_mstatus_diff = csr_mstatus;
    assign csr_mepc_diff    = csr_mepc;
    assign csr_mcause_diff  = csr_mcause;
    assign csr_mtvec_diff   = csr_mtvec;

    `ifndef SYNTHESIS
        always @(posedge clk) begin
            if((!rst) && inst_done) begin
                trace_inst(pc, inst, next_pc);
            end
        end
    `endif

    reg commit_valid_reg;
    always @(posedge clk) begin
        if (rst) begin
            commit_valid_reg <= 1'b0;
        end else begin
            commit_valid_reg <= inst_done;
        end
    end
    assign commit_valid = commit_valid_reg;
    
endmodule
