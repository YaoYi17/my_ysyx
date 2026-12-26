`include "defines.v"

module ysyx_25110285_exu(
    input         clk,
    input         rst,

    input         in_pred_taken,
    output reg    ex_pred_taken,
    output        ex_is_branch,
    output        ex_is_jal,
    output        ex_is_jalr,

    input         in_valid,
    output        in_ready,
    output        out_valid,
    input         out_ready,
    input         flush,

    input  [31:0] in_pc,
    input  [31:0] in_inst,
    input         in_ifu_fault,

    input  [31:0] in_rs1_data,
    input  [31:0] in_rs2_data,
    input  [31:0] in_imm,
    input  [3:0] in_rd_addr,

    input  [3:0]  in_alu_op,
    input  [1:0]  in_alu_src1_sel,
    input         in_alu_src2_sel,

    input         in_is_branch,
    input         in_is_jal,
    input         in_is_jalr,
    input  [2:0]  in_branch_funct3,

    input         in_reg_write_en,
    input  [1:0]  in_wb_src,
    input         in_ls_read_en,
    input         in_ls_write_en,
    input  [2:0]  in_ls_type,

    input  [11:0] in_csr_addr,
    input         in_csr_write_en,
    input  [2:0]  in_csr_funct3,

    input         in_ebreak_taken,
    input         in_ecall_taken,
    input         in_mret_taken,
    input         in_fence_i_taken,

    input  [31:0] csr_rdata,

    output reg [31:0] ex_pc,
    output reg [31:0] ex_inst,
    output reg        ex_ifu_fault,

    output     [31:0] ex_alu_res,
    output reg [31:0] ex_rs2_data,
    output reg [3:0]  ex_rd_addr,
    output            ex_pc_src,

    output reg        ex_reg_write_en,
    output reg [1:0]  ex_wb_src,
    output reg        ex_ls_write_en,
    output reg        ex_ls_read_en,
    output reg [2:0]  ex_ls_type,

    output reg [11:0] ex_csr_addr,
    output reg        ex_csr_write_en,

    output reg        ex_ebreak_taken,
    output reg        ex_ecall_taken,
    output reg        ex_mret_taken,
    output reg        ex_fence_i_taken
);
    reg ex_valid_r;
    wire ready_go = 1'b1;

    assign in_ready  = !rst && (!ex_valid_r || (ready_go && out_ready));
    assign out_valid = ex_valid_r && ready_go;
    wire   pipe_en   = in_valid && in_ready; 

    //ID/EX 寄存器
    reg [31:0] ex_rs1_data_r;
    reg [31:0] ex_imm_r;
    reg [3:0]  ex_alu_op_r;
    reg [1:0]  ex_alu_src1_sel_r;
    reg        ex_alu_src2_sel_r;
    reg        ex_is_branch_r;
    reg        ex_is_jal_r;
    reg        ex_is_jalr_r;
    reg [2:0]  ex_branch_funct3_r;
    reg [2:0]  ex_csr_funct3;

    always @(posedge clk) begin
        if(rst || flush) begin
            ex_valid_r <= 1'b0;
        end else if(in_ready) begin
            ex_valid_r <= in_valid;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            ex_pc              <= 32'b0;
            ex_inst            <= 32'h0000_0013;
            ex_ifu_fault       <= 1'b0;

            ex_rs1_data_r      <= 32'b0;
            ex_rs2_data        <= 32'b0;
            ex_imm_r           <= 32'b0;
            ex_rd_addr         <= 4'b0;

            ex_alu_op_r        <= `ysyx_25110285_ALU_OP_ADD;
            ex_alu_src1_sel_r  <= `ysyx_25110285_SRC1_RS1;
            ex_alu_src2_sel_r  <= `ysyx_25110285_SRC2_RS2;

            ex_is_branch_r     <= 1'b0;
            ex_is_jal_r        <= 1'b0;
            ex_is_jalr_r       <= 1'b0;
            ex_branch_funct3_r <= 3'b0;

            ex_reg_write_en    <= 1'b0;
            ex_wb_src          <= `ysyx_25110285_WB_ALU;
            ex_ls_write_en    <= 1'b0;
            ex_ls_read_en     <= 1'b0;
            ex_ls_type        <= 3'b0;

            ex_csr_addr        <= 12'b0;
            ex_csr_write_en    <= 1'b0;
            ex_csr_funct3      <= 3'b0;

            ex_ebreak_taken    <= 1'b0;
            ex_ecall_taken     <= 1'b0;
            ex_mret_taken      <= 1'b0;
            ex_fence_i_taken   <= 1'b0;

            ex_pred_taken      <= 1'b0;
        end else if (pipe_en) begin
            ex_pc              <= in_pc;
            ex_inst            <= in_inst;
            ex_ifu_fault       <= in_ifu_fault;

            ex_rs1_data_r      <= in_rs1_data;
            ex_rs2_data        <= in_rs2_data;
            ex_imm_r           <= in_imm;
            ex_rd_addr         <= in_rd_addr;

            ex_alu_op_r        <= in_alu_op;
            ex_alu_src1_sel_r  <= in_alu_src1_sel;
            ex_alu_src2_sel_r  <= in_alu_src2_sel;

            ex_is_branch_r     <= in_is_branch;
            ex_is_jal_r        <= in_is_jal;
            ex_is_jalr_r       <= in_is_jalr;
            ex_branch_funct3_r <= in_branch_funct3;

            ex_reg_write_en    <= in_reg_write_en;
            ex_wb_src          <= in_wb_src;
            ex_ls_write_en    <= in_ls_write_en;
            ex_ls_read_en     <= in_ls_read_en;
            ex_ls_type        <= in_ls_type;

            ex_csr_addr        <= in_csr_addr;
            ex_csr_write_en    <= in_csr_write_en;
            ex_csr_funct3      <= in_csr_funct3;

            ex_ebreak_taken    <= in_ebreak_taken;
            ex_ecall_taken     <= in_ecall_taken;
            ex_mret_taken      <= in_mret_taken;
            ex_fence_i_taken   <= in_fence_i_taken;

            ex_pred_taken      <= in_pred_taken;
        end
    end

    wire [31:0] alu_in1 = (ex_alu_src1_sel_r == `ysyx_25110285_SRC1_PC)   ? ex_pc :
                          (ex_alu_src1_sel_r == `ysyx_25110285_SRC1_ZERO) ? 32'b0 :
                                                              ex_rs1_data_r;

    wire [31:0] alu_in2_raw = (ex_alu_src2_sel_r == `ysyx_25110285_SRC2_IMM) ? ex_imm_r : ex_rs2_data;
    wire        is_csrrw    = (ex_csr_funct3 == `ysyx_25110285_F3_CSRRW) && (ex_wb_src == `ysyx_25110285_WB_CSR);
    wire [31:0] alu_in2     = is_csrrw               ? 32'b0 :
                              (ex_wb_src == `ysyx_25110285_WB_CSR) ? csr_rdata :
                                                       alu_in2_raw;

    ysyx_25110285_alu alu(
        .alu_op(ex_alu_op_r),
        .alu_in1(alu_in1),
        .alu_in2(alu_in2),
        .alu_res(ex_alu_res)
    );

    reg branch_cond;
    always @(*) begin
        case (ex_branch_funct3_r)
            `ysyx_25110285_F3_BEQ:  branch_cond = (ex_rs1_data_r == ex_rs2_data);
            `ysyx_25110285_F3_BNE:  branch_cond = (ex_rs1_data_r != ex_rs2_data);
            `ysyx_25110285_F3_BLT:  branch_cond = ($signed(ex_rs1_data_r) <  $signed(ex_rs2_data));
            `ysyx_25110285_F3_BGE:  branch_cond = ($signed(ex_rs1_data_r) >= $signed(ex_rs2_data));
            `ysyx_25110285_F3_BLTU: branch_cond = (ex_rs1_data_r <  ex_rs2_data);
            `ysyx_25110285_F3_BGEU: branch_cond = (ex_rs1_data_r >= ex_rs2_data);
            default:  branch_cond = 1'b0;
        endcase
    end

    assign ex_pc_src = ex_is_jal_r || ex_is_jalr_r || (ex_is_branch_r && branch_cond);

    assign ex_is_branch = ex_is_branch_r;
    assign ex_is_jal    = ex_is_jal_r;
    assign ex_is_jalr   = ex_is_jalr_r;

endmodule
