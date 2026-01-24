`include "defines.v"
module idu(
    input [31:0] inst,
    input [`REG_DATA_WIDTH-1:0] rs1_data, rs2_data,
    output reg [`REG_ADDR_WIDTH-1:0] rs1_addr, rs2_addr, rd_addr,
    output reg [`REG_DATA_WIDTH-1:0] imm,
    output reg [3:0]alu_op,
    output reg reg_wirte_en,
    output reg [31:0] alu_in1,
    output reg [31:0] alu_in2,
    output reg pc_src,
    output reg wb_src  
);
wire [6:0] opcode = inst[6:0];
wire [6:0] funct7 = inst[31:25];
wire [2:0] funct3 = inst[14:12];

assign rs1_addr = inst[19:15];
assign rs2_addr = inst[24:20];
assign rd_addr  = inst[11:7];

always @* begin
    imm = 32'b0;
    reg_wirte_en = 1'b0;
    alu_op = `ALU_ADD;
    alu_in1 = 32'b0;
    alu_in2 = 32'b0;
    pc_src = 1'b0;
    wb_src = 1'b0;

    case(opcode)
        `OP_ADDI:begin 
            case(funct3)
                `FUNCT_3_ADDI:begin
                    imm = {{20{inst[31]}},inst[31:20]};
                    alu_op = `ALU_ADD;
                    reg_wirte_en = 1;
                    alu_in1 = rs1_data;
                    alu_in2 = imm;
                    wb_src = 1'b0;
                end
                default:;
            endcase
        end
        `OP_JALR:begin
            case(funct3)
                `FUNCT_3_JALR:begin
                    pc_src = 1'b1;
                    wb_src = 1'b1;
                    reg_wirte_en = 1'b1;
                    imm = {{20{inst[31]}},inst[31:20]};
                    alu_in1 = rs1_data;
                    alu_in2 = imm;
                end
                default:;
            endcase
        end
        default:;
    endcase
end
endmodule
