module top(
    input clk,
    input rst,
    input [31:0] inst,
    output [31:0] pc,

    output  pc_src_debug,
    output [31:0] rs1_data_debug
); 
    reg  [31:0] pc_reg;
    wire [4:0]  rs1_addr, rs2_addr, rd_addr;
    wire [31:0] rs1_data, rs2_data, imm;
    wire [31:0] alu_in1, alu_in2, alu_res;
    wire [3:0]  alu_op;
    wire        reg_wirte_en;
    wire        pc_src; //1 跳转 , 0 PC+4
    wire        wb_src; //1 写回 PC+4 , 0 写回 ALU 结果

    reg [31:0] pc_plus4;
    reg [31:0] jalr_target;
    reg [31:0] next_pc; 
    
    always @* begin
        pc_plus4 = pc_reg + 4;
        jalr_target = (rs1_data + imm) & 32'hfffffffe;

        if (pc_src) begin
            next_pc = jalr_target;
        end else begin
            next_pc = pc_plus4;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            pc_reg <= 32'h0;
        end else begin
            pc_reg <= next_pc;
        end
    end

    assign pc = pc_reg;

    idu my_idu(
        .inst(inst),
        .rs1_data(rs1_data),
        .rs2_data(rs2_data),
        .rs1_addr(rs1_addr),
        .rs2_addr(rs2_addr),
        .rd_addr(rd_addr),
        .imm(imm),
        .alu_op(alu_op),
        .reg_wirte_en(reg_wirte_en),
        .alu_in1(alu_in1),
        .alu_in2(alu_in2),
        .pc_src(pc_src),
        .wb_src(wb_src)
    );

    assign alu_res = alu_in1 + alu_in2;

    wire [31:0] final_wb_data = wb_src ? pc_plus4 : alu_res;

    RegisterFile my_rf(
        .clk(clk),
        .wdata(final_wb_data),
        .waddr(rd_addr),
        .wen(reg_wirte_en),
        .raddr1(rs1_addr),
        .raddr2(rs2_addr),
        .rdata1(rs1_data),
        .rdata2(rs2_data)
    );

    assign pc_src_debug = pc_src;
    assign rs1_data_debug = rs1_data;

endmodule
