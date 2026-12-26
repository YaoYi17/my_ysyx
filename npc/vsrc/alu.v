`include "defines.v"

module ysyx_25110285_alu(
    input  [3:0]   alu_op,
    input  [31:0]  alu_in1,
    input  [31:0]  alu_in2,
    output reg [31:0]  alu_res
    //output         alu_zero
);

    // 1. 共享 1 个 32 位加减法器实现 ADD / SUB / SLT / SLTU
    wire is_sub = (alu_op == `ysyx_25110285_ALU_OP_SUB)  ||
                  (alu_op == `ysyx_25110285_ALU_OP_SLT)  ||
                  (alu_op == `ysyx_25110285_ALU_OP_SLTU);
    wire [31:0] add_b    = is_sub ? ~alu_in2 : alu_in2;
    wire [32:0] add_full = {1'b0, alu_in1} + {1'b0, add_b} + {32'b0, is_sub};
    wire [31:0] add_res  = add_full[31:0];
    wire        sltu_res = !add_full[32];
    wire        slt_res  = (alu_in1[31] != alu_in2[31]) ? alu_in1[31] : add_res[31];

    // 2. 共享 1 个 32 位桶形右移器实现 SLL / SRL / SRA（左移通过零面积位翻转复用）
    wire is_sll = (alu_op == `ysyx_25110285_ALU_OP_SLL);
    wire is_sra = (alu_op == `ysyx_25110285_ALU_OP_SRA);

    wire [31:0] rev_in;
    wire [31:0] shift_raw;
    wire [31:0] rev_out;
    genvar gi;
    generate
        for (gi = 0; gi < 32; gi = gi + 1) begin : gen_bitrev
            assign rev_in[gi]  = alu_in1[31 - gi];
            assign rev_out[gi] = shift_raw[31 - gi];
        end
    endgenerate

    wire [31:0] shift_src  = is_sll ? rev_in : alu_in1;
    wire        shift_sign = is_sra ? alu_in1[31] : 1'b0;
    wire [32:0] shift_ext  = $signed({shift_sign, shift_src}) >>> alu_in2[4:0];
    assign      shift_raw  = shift_ext[31:0];
    wire [31:0] shift_res  = is_sll ? rev_out : shift_raw;

    always@(*)begin
        case (alu_op)
            `ysyx_25110285_ALU_OP_ADD,
            `ysyx_25110285_ALU_OP_SUB : alu_res = add_res;
            `ysyx_25110285_ALU_OP_SRL,
            `ysyx_25110285_ALU_OP_SLL,
            `ysyx_25110285_ALU_OP_SRA : alu_res = shift_res;
            `ysyx_25110285_ALU_OP_SLTU: alu_res = {31'b0, sltu_res};
            `ysyx_25110285_ALU_OP_SLT : alu_res = {31'b0, slt_res};
            `ysyx_25110285_ALU_OP_XOR : alu_res = alu_in1 ^ alu_in2;
            `ysyx_25110285_ALU_OP_OR  : alu_res = alu_in1 | alu_in2;
            `ysyx_25110285_ALU_OP_AND : alu_res = alu_in1 & alu_in2;
            `ysyx_25110285_ALU_OP_LUI : alu_res = alu_in2;
            default                   : alu_res = 32'b0;
        endcase
    end

    //assign alu_zero = (alu_res == 32'b0);

endmodule
