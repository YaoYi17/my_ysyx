`include "defines.v"

module wbu(
    input [1:0] wb_src,
    input [31:0] alu_res,
    input [31:0] pc_plus4,
    input [31:0] mem_rdata,
    input [31:0] csr_rdata,
    output reg [31:0] final_wb_data
);
    always @(*) begin
        case(wb_src)
            `WB_ALU:final_wb_data = alu_res;
            `WB_PC :final_wb_data = pc_plus4;
            `WB_MEM:final_wb_data = mem_rdata;
            `WB_CSR:final_wb_data = csr_rdata; // rd = 旧 CSR 值
            default:final_wb_data = alu_res;
        endcase
    end
endmodule
