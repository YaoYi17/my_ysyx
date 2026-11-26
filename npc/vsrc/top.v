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

    wire inst_valid;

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

    wire [31:0] rom_inst;
    wire [31:0] ifu_addr;

    wire        rom_addr_valid;
    wire        rom_addr_ready;
    wire        rom_inst_valid;
    wire        rom_inst_ready;

    //wire        ifu_valid;

    IROM my_irom(
        .clk(clk),
        .rst(rst),

        .addr(ifu_addr),
        .addr_valid(rom_addr_valid),
        .addr_ready(rom_addr_ready),

        .inst(rom_inst),
        .inst_valid(rom_inst_valid),
        .inst_ready(rom_inst_ready)
    );

    ifu my_ifu(
        .clk(clk),
        .rst(rst),
        .pc_src(pc_src),
        .jalr_target(jalr_target),
        .ecall_taken(ecall_taken),
        .mret_taken(mret_taken),
        .csr_mtvec(csr_mtvec),
        .csr_mepc(csr_mepc),

        .pc(pc),
        .ifu_inst(inst),
        .next_pc(next_pc),

        .ifu_valid(inst_valid),

        .addr(ifu_addr),
        .addr_valid(rom_addr_valid),
        .addr_ready(rom_addr_ready),

        .inst(rom_inst),
        .inst_ready(rom_inst_ready),
        .inst_valid(rom_inst_valid)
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
        .clk(clk),
        .rst(rst),
        .addr(alu_res),
        .wdata_in(rs2_data),
        .mem_type(mem_type),
        .mem_we(mem_we),
        .mem_re(mem_re),

        .inst_valid(inst_valid),

        .mem_rdata(mem_rdata)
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

        .inst_valid(inst_valid),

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

        .inst_valid(inst_valid),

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
            if((!rst) && inst_valid) begin
                trace_inst(pc, inst, next_pc);
            end
        end
    `endif

    reg commit_valid_reg;
    always @(posedge clk) begin
        if (rst) begin
            commit_valid_reg <= 1'b0;
        end else begin
            commit_valid_reg <= inst_valid;
        end
    end
    assign commit_valid = commit_valid_reg;
    
endmodule
