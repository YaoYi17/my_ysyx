`include "defines.v"

module ysyx_25110285_alu(
    input  [3:0]   alu_op,
    input  [31:0]  alu_in1,
    input  [31:0]  alu_in2,
    output reg [31:0]  alu_res
    //output         alu_zero
);

    always@(*)begin
        case (alu_op)
            `ysyx_25110285_ALU_OP_ADD : alu_res = alu_in1 +   alu_in2;
            `ysyx_25110285_ALU_OP_SUB : alu_res = alu_in1 -   alu_in2;
            `ysyx_25110285_ALU_OP_SRL : alu_res = alu_in1 >> alu_in2[4:0];
            `ysyx_25110285_ALU_OP_SLL : alu_res = alu_in1 << alu_in2[4:0];
            `ysyx_25110285_ALU_OP_SLTU: alu_res = ($unsigned(alu_in1) < $unsigned(alu_in2)) ? 32'b1 : 32'b0;
            `ysyx_25110285_ALU_OP_SLT : alu_res = ($signed  (alu_in1)   < $signed(alu_in2)) ? 32'b1 : 32'b0;
            `ysyx_25110285_ALU_OP_XOR : alu_res = alu_in1 ^   alu_in2;
            `ysyx_25110285_ALU_OP_OR  : alu_res = alu_in1 |   alu_in2;
            `ysyx_25110285_ALU_OP_AND : alu_res = alu_in1 &   alu_in2;
            `ysyx_25110285_ALU_OP_LUI : alu_res = alu_in2;
            `ysyx_25110285_ALU_OP_SRA : alu_res =$signed(alu_in1) >>> alu_in2[4:0];
            default     : alu_res = 32'b0;
        endcase
    end

    //assign alu_zero = (alu_res == 32'b0);

endmodule
