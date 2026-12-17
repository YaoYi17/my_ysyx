`include "defines.v"

module idu(
    input  [31:0] inst,
    input  [31:0] rs1_data, 
    input  [31:0] rs2_data,
    input  [31:0] pc,
    
    //input         ifu_valid,

    output [3:0]  rs1_addr, 
    output [3:0]  rs2_addr,
    output [3:0]  rd_addr,
    //output reg [31:0] imm,
    output reg [3:0]  alu_op,
    output reg        reg_write_en,
    output reg [31:0] alu_in1,
    output reg [31:0] alu_in2,
    output reg        pc_src,
    output reg [1:0]  wb_src,         // 0: ALU, 1: PC+4, 2: MEM
    output reg        mem_write_en,
    output reg        mem_read_en,
    output reg [2:0]  mem_type,       // 0: word, 1: half, 2: byte

    output reg [11:0] csr_addr,
    output reg        csr_write_en,

    output reg        ecall_taken,
    output reg        mret_taken,

    output reg        fance_i_taken,

    output reg [2:0]  csr_funct3
);
    wire [6:0] opcode = inst[6:0];
    wire [6:0] funct7 = inst[31:25];
    wire [2:0] funct3 = inst[14:12];
    wire [5:0] funct6 = inst[31:26];
    reg [31:0] imm;

    assign rs1_addr = inst[18:15];
    assign rs2_addr = inst[23:20];
    assign rd_addr  = inst[10:7];

    `ifndef SYNTHESIS
        import "DPI-C" function void set_npc_state(input int state);
    `endif

    wire [31:0] i_imm = {{20{inst[31]}},inst[31:20]};
    wire [31:0] s_imm = {{20{inst[31]}},inst[31:25],inst[11:7]};
    wire [31:0] b_imm = {{19{inst[31]}},inst[31],inst[7],inst[30:25],inst[11:8],1'b0};
    wire [31:0] u_imm = {inst[31:12],12'b0};
    wire [31:0] j_imm = {{11{inst[31]}}, inst[31], inst[19:12], inst[20], inst[30:21], 1'b0};

    always @* begin

        fence_i_taken  = 1'b0;

        imm            = 32'b0;
        alu_op         = `ALU_OP_ADD; 
        alu_in1        = 32'b0;
        alu_in2        = 32'b0;
        pc_src         = 1'b0;
        wb_src         = `WB_ALU;
        reg_write_en   = 1'b0;
        mem_write_en   = 1'b0;
        mem_read_en    = 1'b0;
        mem_type       = 3'b0;

        csr_addr       = 12'b0;
        csr_write_en   = 1'b0;

        ecall_taken    = 1'b0;
        mret_taken     = 1'b0;
        csr_funct3     = 3'b0;

        case(opcode)
        
            `OP_FENCE:begin
                if(funct3 == `F3_FENCE_I)begin
                    fence_i_taken == 1'b1;
                end
            end

            `OP_I_IMM:begin 
                imm = i_imm;
                reg_write_en = 1'b1;
                alu_in1 = rs1_data;
                case(funct3)
                    `F3_ADDI:begin alu_in2 = imm;                alu_op = `ALU_OP_ADD;end
                    `F3_XORI:begin alu_in2 = imm;                alu_op = `ALU_OP_XOR;end
                    `F3_ANDI:begin alu_in2 = imm;                alu_op = `ALU_OP_AND;end
                    `F3_ORI :begin alu_in2 = imm;                alu_op = `ALU_OP_OR ;end
                    `F3_SLLI:begin alu_in2 = {27'b0,inst[24:20]};alu_op = `ALU_OP_SLL;end
                    `F3_SLTI:begin alu_in2 = imm;                alu_op = `ALU_OP_SLT;end
                    `F3_SLTIU:begin alu_in2 = imm;               alu_op = `ALU_OP_SLTU;end
                    `F3_SR:case(funct6)
                        `F6_SRAI:begin alu_in2 = {27'b0,inst[24:20]};alu_op = `ALU_OP_SRA;end
                        `F6_SRLI:begin alu_in2 = {27'b0,inst[24:20]};alu_op = `ALU_OP_SRL;end
                        default:;
                        endcase
                    default:;
                endcase
            end
            `OP_I_LOAD:begin
                reg_write_en = 1'b1;
                mem_read_en  = 1'b1;
                alu_in1      = rs1_data;
                alu_in2      = i_imm;
                alu_op       = `ALU_OP_ADD;
                wb_src       = `WB_MEM;
                case(funct3)
                    `F3_LB : mem_type = `MEM_TYPE_BYTE;
                    `F3_LH : mem_type = `MEM_TYPE_HALF;
                    `F3_LW : mem_type = `MEM_TYPE_WORD;
                    `F3_LBU: mem_type = `MEM_TYPE_BYTE_U;
                    `F3_LHU: mem_type = `MEM_TYPE_HALF_U;
                    default:;
                endcase
            end
            `OP_I_JALR:begin 
                case(funct3)
                    `F3_JALR:begin
                        reg_write_en = 1'b1;
                        pc_src       = 1'b1;
                        alu_in1      = rs1_data;
                        alu_in2      = i_imm;
                        alu_op       = `ALU_OP_ADD;
                        wb_src       = `WB_PC;
                    end
                    default:;
                endcase
            end
            `OP_R:begin
                reg_write_en = 1'b1;
                alu_in1      = rs1_data;
                alu_in2      = rs2_data;
                case(funct3)
                    `F3_AND :alu_op = `ALU_OP_AND;
                    `F3_OR  :alu_op = `ALU_OP_OR;
                    `F3_SLL :alu_op = `ALU_OP_SLL;
                    `F3_SLT :alu_op = `ALU_OP_SLT;
                    `F3_SLTU:alu_op = `ALU_OP_SLTU;
                    `F3_XOR :alu_op = `ALU_OP_XOR;
                    `F3_ADD_SUB:begin
                        case(funct7)
                            `F7_ADD: alu_op = `ALU_OP_ADD;
                            `F7_SUB: alu_op = `ALU_OP_SUB;
                            default:;
                        endcase
                    end 
                    `F3_SRA_SRL:begin
                        case(funct7)
                            `F7_SRA: alu_op = `ALU_OP_SRA;
                            `F7_SRL: alu_op = `ALU_OP_SRL;
                            default:;
                        endcase
                    end
                endcase
            end
            `OP_S:begin
                mem_write_en = 1'b1;
                alu_in1 = rs1_data;
                alu_in2 = s_imm; 
                alu_op = `ALU_OP_ADD;
                case(funct3)
                    `F3_SB:mem_type = `MEM_TYPE_BYTE;
                    `F3_SH:mem_type = `MEM_TYPE_HALF;
                    `F3_SW:mem_type = `MEM_TYPE_WORD;
                    default:;
                endcase
            end
            `OP_U_LUI:begin
                reg_write_en = 1'b1;
                alu_in1      = u_imm;
                alu_in2      = 32'b0;
                alu_op       = `ALU_OP_ADD;
            end
            `OP_U_AUIPC:begin
                reg_write_en = 1'b1;
                alu_in2      = u_imm;
                alu_in1      = pc;
                alu_op       = `ALU_OP_ADD;
            end
            `OP_J:begin 
                reg_write_en = 1'b1;
                pc_src       = 1'b1;
                alu_in1      = pc;
                alu_in2      = j_imm;
                alu_op       = `ALU_OP_ADD;
                wb_src       = `WB_PC;
            end
            `OP_B:begin
                case(funct3)
                    `F3_BEQ: if (rs1_data == rs2_data) pc_src = 1'b1;
                    `F3_BNE: if (rs1_data != rs2_data) pc_src = 1'b1;
                    `F3_BLT: if ($signed(rs1_data) < $signed(rs2_data)) pc_src = 1'b1;
                    `F3_BGE: if ($signed(rs1_data) >= $signed(rs2_data)) pc_src = 1'b1;
                    `F3_BLTU:if (rs1_data < rs2_data) pc_src = 1'b1;
                    `F3_BGEU:if (rs1_data >= rs2_data) pc_src = 1'b1;
                    default: ;
                endcase
                alu_in1 = pc;
                alu_in2 = b_imm;
                alu_op = `ALU_OP_ADD;
            end
            `OP_SYSEMTE:begin
                if(inst == 32'h00100073) begin //ebreak
                    `ifndef SYNTHESIS
                        set_npc_state(0);
                    `endif
                end
                else if(inst == 32'h00000073) begin //ecall
                    ecall_taken  = 1'b1;
                    csr_write_en = 1'b1;
                    csr_addr     = `CSR_MEPC;
                end
                else if(inst == 32'h30200073) begin //mret
                    mret_taken = 1'b1;
                end
                else if (funct3 == `F3_CSRRW  || funct3 == `F3_CSRRS  || funct3 == `F3_CSRRC || funct3 == `F3_CSRRWI || funct3 == `F3_CSRRSI || funct3 == `F3_CSRRCI) begin
                    csr_addr     = inst[31:20];
                    csr_funct3   = funct3;
                    csr_write_en = (funct3 == `F3_CSRRW) || (funct3 == `F3_CSRRWI) || (inst[19:15] != 5'b0);
                    reg_write_en = 1'b1;
                    alu_in1      = rs1_data;
                    alu_op       = `ALU_OP_OR;
                    wb_src       = `WB_CSR;
                end
            end
            default:;
        endcase
    end
endmodule
