`include "defines.v"

module wbu(
    input         clk,
    input         rst,

    input         in_valid,
    output        in_ready,
    output        out_valid, 

    // ---- 来自 MEMU ----
    input  [31:0] in_pc,
    input  [31:0] in_inst,
    input  [31:0] in_next_pc,
    input  [31:0] in_pc_plus4,

    input  [1:0]  in_wb_src,
    input  [31:0] in_alu_res,
    input  [31:0] in_mem_rdata,
    input  [31:0] in_csr_rdata,
    input  [3:0]  in_rd_addr,
    input         in_reg_write_en,

    input  [11:0] in_csr_addr,
    input         in_csr_write_en,
    input         in_exc_taken,
    input  [31:0] in_exc_cause,
    input         in_mret_taken,

    input         in_ebreak_taken,
    input         in_is_mmio,

    // ---- 发往 RF / CSR / DiffTest ----
    output reg [31:0] wb_pc,
    output reg [31:0] wb_inst,
    output reg [31:0] wb_next_pc,

    output reg [31:0] wb_alu_res,
    output reg [3:0]  wb_rd_addr,
    output reg        wb_reg_write_en,
    output reg [31:0] final_wb_data,

    output reg [11:0] wb_csr_addr,
    output reg        wb_csr_write_en,
    output reg        wb_exc_taken,
    output reg [31:0] wb_exc_cause,
    output reg        wb_mret_taken,

    output reg        wb_ebreak_taken,
    output reg        wb_is_mmio
);

    reg        wb_valid_r;
    reg [1:0]  wb_src_r;
    reg [31:0] wb_pc_plus4_r;
    reg [31:0] wb_mem_rdata_r;
    reg [31:0] wb_csr_rdata_r;

    assign in_ready  = !rst;          // ready_go=1 && out_ready=1
    assign out_valid = wb_valid_r;
    wire   pipe_en   = in_valid && in_ready;

    always @(posedge clk) begin
        if (rst) begin
            wb_valid_r <= 1'b0;
        end else if (in_ready) begin
            wb_valid_r <= in_valid;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            wb_pc           <= 32'b0;
            wb_inst         <= 32'h0000_0013;
            wb_next_pc      <= `RESET_PC;
            wb_pc_plus4_r   <= 32'b0;

            wb_src_r        <= `WB_ALU;
            wb_alu_res      <= 32'b0;
            wb_mem_rdata_r  <= 32'b0;
            wb_csr_rdata_r  <= 32'b0;
            wb_rd_addr      <= 4'b0;
            wb_reg_write_en <= 1'b0;

            wb_csr_addr     <= 12'b0;
            wb_csr_write_en <= 1'b0;
            wb_exc_taken    <= 1'b0;
            wb_exc_cause    <= 32'b0;
            wb_mret_taken   <= 1'b0;

            wb_ebreak_taken <= 1'b0;
            wb_is_mmio      <= 1'b0;
        end else if (pipe_en) begin
            wb_pc           <= in_pc;
            wb_inst         <= in_inst;
            wb_next_pc      <= in_next_pc;
            wb_pc_plus4_r   <= in_pc_plus4;

            wb_src_r        <= in_wb_src;
            wb_alu_res      <= in_alu_res;
            wb_mem_rdata_r  <= in_mem_rdata;
            wb_csr_rdata_r  <= in_csr_rdata;
            wb_rd_addr      <= in_rd_addr;
            wb_reg_write_en <= in_reg_write_en;

            wb_csr_addr     <= in_csr_addr;
            wb_csr_write_en <= in_csr_write_en;
            wb_exc_taken    <= in_exc_taken;
            wb_exc_cause    <= in_exc_cause;
            wb_mret_taken   <= in_mret_taken;

            wb_ebreak_taken <= in_ebreak_taken;
            wb_is_mmio      <= in_is_mmio;
        end
    end

    always @(*) begin
        case (wb_src_r)
            `WB_ALU: final_wb_data = wb_alu_res;
            `WB_PC : final_wb_data = wb_pc_plus4_r;
            `WB_MEM: final_wb_data = wb_mem_rdata_r;
            `WB_CSR: final_wb_data = wb_csr_rdata_r;
            default: final_wb_data = wb_alu_res;
        endcase
    end
    
endmodule
