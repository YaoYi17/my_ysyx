`include "defines.v"
`include "dpi.vh"
//import "DPI-C" function int  pmem_read(input int raddr);

module ifu(

    input clk,
    input rst,
    input pc_src,
    input [31:0] jalr_target,
    input ecall_taken,
    input mret_taken,
    input [31:0] csr_mtvec,
    input [31:0] csr_mepc,

    output [31:0] pc,
    output [31:0] inst,
    output [31:0] next_pc
);

    reg [31:0] pc_reg;
    assign pc = pc_reg;
    wire [31:0] pc_plus4;

    assign pc_plus4 = pc_reg + 4;

    // ---- next_pc优先级（异常 > mret > 跳转 > 顺序）----
    assign next_pc = (ecall_taken) ? csr_mtvec :
                 (mret_taken)  ? csr_mepc  :
                 (pc_src)      ? jalr_target : pc_plus4;

    `ifdef SYNTHESIS
        sram imem(
            .clk(clk),
            .rst(rst),
            .raddr(pc_reg[9:2]),
            .rdata(inst),
            .wen(1'b0),
            .waddr(8'b0),
            .wdata(32'b0),
            .wmask(4'b0)
        );
    `else
        assign inst = pmem_read(pc_reg);
    `endif

    always @(posedge clk) begin
        if (rst) begin
            pc_reg <= 32'h8000_0000;
        end else begin
            pc_reg <= next_pc;
        end
    end

endmodule
