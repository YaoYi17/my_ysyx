`include "defines.v"

module idu(

    input  rst,
    input  clk,

    input      ifu_pred_taken,
    output reg id_pred_taken,

    //input  lsu_done,
    input  [31:0] ifu_pc,
    input  [31:0] ifu_inst,
    input  ifu_fault,
    input  in_valid,
    output in_ready,
    output out_valid,
    output [31:0] id_pc,
    output [31:0] id_inst,
    output id_ifu_fault,
    output reg ebreak_taken,

    input out_ready,
    input flush,

    input hazard_stall,

    output reg [31:0] imm,
    output reg [1:0]  alu_src1_sel,
    output reg        alu_src2_sel,
    output reg        is_branch,
    output reg        is_jal,
    output reg        is_jalr,
    output     [2:0]  branch_funct3,
    output reg        rs1_used,
    output reg        rs2_used,

    //input  [31:0] rs1_data,
    //input  [31:0] rs2_data,

    output [3:0]  rs1_addr, 
    output [3:0]  rs2_addr,
    output [3:0]  rd_addr,
    //output reg [31:0] imm,
    output reg [3:0]  alu_op,
    output reg        reg_write_en,
    //output reg [31:0] alu_in1,
    //output reg [31:0] alu_in2,
    //output reg        pc_src,
    output reg [1:0]  wb_src,         // 0: ALU, 1: PC+4, 2: MEM
    output reg        ls_write_en,
    output reg        ls_read_en,
    output reg [2:0]  ls_type,       // 0: word, 1: half, 2: byte

    output reg [11:0] csr_addr,
    output reg        csr_write_en,

    output reg        ecall_taken,
    output reg        mret_taken,

    output reg        fence_i_taken,

    output reg [2:0]  csr_funct3
);

    //localparam  IF_ID_IDLE = 1'b0;
    //localparam  IF_ID_FULL = 1'b1;
    //reg state;

    reg [31:0] if_id_inst;
    reg [31:0] if_id_pc;
    reg        if_id_ifu_fault;
    reg        id_valid_r;

    wire ready_go = !hazard_stall;
    wire pipe_en;

    assign branch_funct3 = if_id_inst[14:12];

    assign in_ready  = !rst && (!id_valid_r || (ready_go && out_ready));
    assign out_valid = id_valid_r && ready_go;
    assign pipe_en   = in_valid && in_ready;

    assign id_pc        = if_id_pc;
    assign id_inst      = if_id_inst;
    assign id_ifu_fault = if_id_ifu_fault;

    always @(posedge clk) begin
        if (rst || flush) begin
            id_valid_r <= 1'b0;
        end else if (in_ready) begin
            id_valid_r <= in_valid;
        end
    end

    always @(posedge clk) begin
        if(rst) begin
            if_id_inst      <= 32'h0000_0013;
            if_id_pc        <= 32'b0;
            if_id_ifu_fault <= 1'b0;
            id_pred_taken   <= 1'b0;
        end else if (pipe_en) begin
            if_id_pc        <= ifu_pc;
            if_id_inst      <= ifu_inst;
            if_id_ifu_fault <= ifu_fault;
            id_pred_taken   <= ifu_pred_taken;
        end
    end


    wire [6:0] opcode = if_id_inst[6:0];
    wire [6:0] funct7 = if_id_inst[31:25];
    wire [2:0] funct3 = if_id_inst[14:12];
    wire [5:0] funct6 = if_id_inst[31:26];

    assign rs1_addr = if_id_inst[18:15];
    assign rs2_addr = if_id_inst[23:20];
    assign rd_addr  = if_id_inst[10:7];

    wire [31:0] i_imm = {{20{if_id_inst[31]}},if_id_inst[31:20]};
    wire [31:0] s_imm = {{20{if_id_inst[31]}},if_id_inst[31:25],if_id_inst[11:7]};
    wire [31:0] b_imm = {{19{if_id_inst[31]}},if_id_inst[31],if_id_inst[7],if_id_inst[30:25],if_id_inst[11:8],1'b0};
    wire [31:0] u_imm = {if_id_inst[31:12],12'b0};
    wire [31:0] j_imm = {{11{if_id_inst[31]}}, if_id_inst[31], if_id_inst[19:12], if_id_inst[20], if_id_inst[30:21], 1'b0};

    always @* begin

        fence_i_taken  = 1'b0;

        alu_src1_sel = `SRC1_RS1;
        alu_src2_sel = `SRC2_RS2;
        is_branch     = 1'b0;
        is_jal        = 1'b0;
        is_jalr       = 1'b0;
        rs1_used      = 1'b0;
        rs2_used      = 1'b0;

        imm            = 32'b0;
        alu_op         = `ALU_OP_ADD; 
        //alu_in1        = 32'b0;
        //alu_in2        = 32'b0;
        //pc_src         = 1'b0;
        wb_src         = `WB_ALU;
        reg_write_en   = 1'b0;
        ls_write_en   = 1'b0;
        ls_read_en    = 1'b0;
        ls_type       = 3'b0;

        csr_addr       = 12'b0;
        csr_write_en   = 1'b0;
        
        ebreak_taken   = 1'b0;
        ecall_taken    = 1'b0;
        mret_taken     = 1'b0;
        csr_funct3     = 3'b0;

        case(opcode)

            `OP_FENCE:begin
                if(funct3 == `F3_FENCE_I)begin
                    fence_i_taken = 1'b1;
                end
            end

            `OP_I_IMM:begin 
                imm = i_imm;
                reg_write_en = 1'b1;
                //alu_in1 = rs1_data;
                alu_src1_sel = `SRC1_RS1;
                alu_src2_sel = `SRC2_IMM;
                rs1_used     = 1'b1;
                case(funct3)
                    `F3_ADDI :begin alu_op = `ALU_OP_ADD ;end
                    `F3_XORI :begin alu_op = `ALU_OP_XOR ;end
                    `F3_ANDI :begin alu_op = `ALU_OP_AND ;end
                    `F3_ORI  :begin alu_op = `ALU_OP_OR  ;end
                    `F3_SLTI :begin alu_op = `ALU_OP_SLT ;end
                    `F3_SLTIU:begin alu_op = `ALU_OP_SLTU;end
                    `F3_SLLI:  begin imm = {27'b0, if_id_inst[24:20]}; alu_op = `ALU_OP_SLL; end
                    `F3_SR:case(funct6)
                        `F6_SRAI:begin imm = {27'b0,if_id_inst[24:20]}; alu_op = `ALU_OP_SRA;end
                        `F6_SRLI:begin imm = {27'b0,if_id_inst[24:20]}; alu_op = `ALU_OP_SRL;end
                        default:;
                        endcase
                    default:;
                endcase
            end
            `OP_I_LOAD:begin
                reg_write_en = 1'b1;
                ls_read_en  = 1'b1;
                //alu_in1      = rs1_data;
                //alu_in2      = i_imm;
                alu_src1_sel = `SRC1_RS1;
                alu_src2_sel = `SRC2_IMM;
                imm          = i_imm;
                rs1_used     = 1'b1;
                alu_op       = `ALU_OP_ADD;
                wb_src       = `WB_MEM;
                case(funct3)
                    `F3_LB : ls_type = `MEM_TYPE_BYTE;
                    `F3_LH : ls_type = `MEM_TYPE_HALF;
                    `F3_LW : ls_type = `MEM_TYPE_WORD;
                    `F3_LBU: ls_type = `MEM_TYPE_BYTE_U;
                    `F3_LHU: ls_type = `MEM_TYPE_HALF_U;
                    default:;
                endcase
            end
            
            `OP_I_JALR:begin 
                if (funct3 == `F3_JALR) begin
                    reg_write_en = 1'b1;
                    //pc_src       = 1'b1;
                    //alu_in1      = rs1_data;
                    //alu_in2      = i_imm;
                    is_jalr      = 1'b1;
                    alu_src1_sel = `SRC1_RS1;
                    alu_src2_sel = `SRC2_IMM;
                    imm          = i_imm;
                    rs1_used     = 1'b1;
                    alu_op       = `ALU_OP_ADD;
                    wb_src       = `WB_PC;
                    end
            end
            `OP_R:begin
                reg_write_en = 1'b1;
                //alu_in1      = rs1_data;
                //alu_in2      = rs2_data;
                alu_src1_sel = `SRC1_RS1;
                alu_src2_sel = `SRC2_RS2;
                rs1_used     = 1'b1;
                rs2_used     = 1'b1;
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
                ls_write_en = 1'b1;
                //alu_in1 = rs1_data;
                //alu_in2 = s_imm;
                alu_src1_sel = `SRC1_RS1;
                alu_src2_sel = `SRC2_IMM;
                imm          = s_imm;
                rs1_used     = 1'b1;
                rs2_used     = 1'b1; 
                alu_op = `ALU_OP_ADD;
                case(funct3)
                    `F3_SB:ls_type = `MEM_TYPE_BYTE;
                    `F3_SH:ls_type = `MEM_TYPE_HALF;
                    `F3_SW:ls_type = `MEM_TYPE_WORD;
                    default:;
                endcase
            end
            `OP_U_LUI:begin
                reg_write_en = 1'b1;
                //alu_in1      = u_imm;
                //alu_in2      = 32'b0;
                alu_src1_sel = `SRC1_ZERO;
                alu_src2_sel = `SRC2_IMM;
                imm          = u_imm;
                alu_op       = `ALU_OP_ADD;
            end
            `OP_U_AUIPC:begin
                reg_write_en = 1'b1;
                //alu_in2      = u_imm;
                //alu_in1      = if_id_pc;
                alu_src1_sel = `SRC1_PC;
                alu_src2_sel = `SRC2_IMM;
                imm          = u_imm;  
                alu_op       = `ALU_OP_ADD;
            end
            `OP_J:begin 
                reg_write_en = 1'b1;
                //pc_src       = 1'b1;
                //alu_in1      = if_id_pc;
                //alu_in2      = j_imm;
                is_jal       = 1'b1;
                alu_src1_sel = `SRC1_PC;
                alu_src2_sel = `SRC2_IMM;
                imm          = j_imm;
                alu_op       = `ALU_OP_ADD;
                wb_src       = `WB_PC;
            end
            `OP_B:begin
                is_branch    = 1'b1;
                rs1_used     = 1'b1;
                rs2_used     = 1'b1;
                alu_src1_sel = `SRC1_PC;
                alu_src2_sel = `SRC2_IMM;
                imm          = b_imm;
                alu_op       = `ALU_OP_ADD;
            end

            `OP_SYSEMTE:begin
                if(if_id_inst == 32'h00100073) begin //ebreak
                    ebreak_taken = 1'b1;
                end
                else if(if_id_inst == 32'h00000073) begin //ecall
                    ecall_taken  = 1'b1;
                    csr_write_en = 1'b1;
                    csr_addr     = `CSR_MEPC;
                end
                else if(if_id_inst == 32'h30200073) begin //mret
                    mret_taken = 1'b1;
                end
                else if (funct3 == `F3_CSRRW  || funct3 == `F3_CSRRS  || funct3 == `F3_CSRRC || funct3 == `F3_CSRRWI || funct3 == `F3_CSRRSI || funct3 == `F3_CSRRCI) begin
                    csr_addr     = if_id_inst[31:20];
                    csr_funct3   = funct3;
                    csr_write_en = (funct3 == `F3_CSRRW) || (funct3 == `F3_CSRRWI) || (if_id_inst[19:15] != 5'b0);
                    reg_write_en = 1'b1;
                    //alu_in1      = rs1_data;
                    alu_src1_sel = `SRC1_RS1;
                    rs1_used     = 1'b1;
                    alu_op       = `ALU_OP_OR;
                    wb_src       = `WB_CSR;
                end
            end
            default:;
        endcase
    end
endmodule
