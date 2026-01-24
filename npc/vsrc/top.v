`include "defines.v"
module top(
    input clk,
    input rst,
    input [31:0] inst,
    output reg [31:0] pc
); 
wire pc_src, wb_src;
reg [31:0] pc_reg;
wire [4:0] rs1_addr, rs2_addr, rd_addr;
wire [31:0] rs1_data, rs2_data, imm, alu_in1, alu_in2, alu_res;
wire [3:0] alu_op;
wire reg_wirte_en;
wire [31:0]pc_plus4 = pc + 4;
wire [31:0]final_wb_data = wb_src ? pc_plus4 : alu_res; 


always @(posedge clk) begin
    if (rst) begin
        pc_reg <= 32'h0;
    end else begin
        pc_reg <= pc_reg + 4;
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
    .alu_in2(alu_in2)
);
assign alu_res = alu_in1 + alu_in2;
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
endmodule
