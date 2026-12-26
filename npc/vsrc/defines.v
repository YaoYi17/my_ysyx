`ifndef ysyx_25110285___DEFINES_V__
`define ysyx_25110285___DEFINES_V__

`ifdef NPC_SIM
`define ysyx_25110285_RESET_PC 32'h8000_0000
`else
`define ysyx_25110285_RESET_PC 32'h3000_0000
`endif

`ifndef ysyx_25110285_ICACHE_OFFSET_WIDTH
`define ysyx_25110285_ICACHE_OFFSET_WIDTH 4
`endif

`ifndef ysyx_25110285_ICACHE_INDEX_WIDTH
`define ysyx_25110285_ICACHE_INDEX_WIDTH 1
`endif

`define ysyx_25110285_MEM_TYPE_WORD 3'b000
`define ysyx_25110285_MEM_TYPE_HALF 3'b001
`define ysyx_25110285_MEM_TYPE_BYTE 3'b010
`define ysyx_25110285_MEM_TYPE_BYTE_U 3'b011
`define ysyx_25110285_MEM_TYPE_HALF_U 3'b100

`define ysyx_25110285_WB_ALU 2'b00
`define ysyx_25110285_WB_PC  2'b01
`define ysyx_25110285_WB_MEM 2'b10

`define ysyx_25110285_OP_I_IMM    7'b0010011  // ADDI, XORI, ANDI, ORI, SLLI, SLTI, SLTIU, SRLI, SRAI
`define ysyx_25110285_OP_I_LOAD   7'b0000011  // LW, LB, LBU, LH, LHU
`define ysyx_25110285_OP_I_JALR   7'b1100111  // JALR
`define ysyx_25110285_OP_R        7'b0110011  // ADD, SUB, SLT, XOR, OR, SLL, SRA, SRL, AND, SLTU
`define ysyx_25110285_OP_S        7'b0100011  // SW, SH, SB
`define ysyx_25110285_OP_U_LUI    7'b0110111  // LUI 
`define ysyx_25110285_OP_U_AUIPC  7'b0010111  // AUIPC
`define ysyx_25110285_OP_J        7'b1101111  // JAL
`define ysyx_25110285_OP_B        7'b1100011  // BEQ, BNE, BLT, BGE, BLTU, BGEU
`define ysyx_25110285_OP_SYSEMTE  7'b1110011  // ebreak, ecall

`define ysyx_25110285_OP_FENCE    7'b0001111
`define ysyx_25110285_F3_FENCE_I  3'b001
//I_IMM
`define ysyx_25110285_F3_ADDI      3'b000
`define ysyx_25110285_F3_XORI      3'b100
`define ysyx_25110285_F3_ANDI      3'b111
`define ysyx_25110285_F3_SR        3'b101
`define ysyx_25110285_F3_SLLI      3'b001
`define ysyx_25110285_F3_ORI       3'b110
`define ysyx_25110285_F3_SLTI      3'b010
`define ysyx_25110285_F3_SLTIU     3'b011
`define ysyx_25110285_F6_SRAI      6'b010000
`define ysyx_25110285_F6_SRLI      6'b000000
`define ysyx_25110285_F7_SLLI      7'b0000000
//I_LOAD
`define ysyx_25110285_F3_LB        3'b000
`define ysyx_25110285_F3_LH        3'b001
`define ysyx_25110285_F3_LW        3'b010
`define ysyx_25110285_F3_LBU       3'b100
`define ysyx_25110285_F3_LHU       3'b101
//I_JALR
`define ysyx_25110285_F3_JALR      3'b000
//R
`define ysyx_25110285_F3_ADD_SUB   3'b000
`define ysyx_25110285_F3_AND       3'b111
`define ysyx_25110285_F3_OR        3'b110
`define ysyx_25110285_F3_SLL       3'b001
`define ysyx_25110285_F3_SLT       3'b010
`define ysyx_25110285_F3_SLTU      3'b011
`define ysyx_25110285_F3_SRA_SRL   3'b101
`define ysyx_25110285_F3_XOR       3'b100
`define ysyx_25110285_F7_ADD       7'b0000000
`define ysyx_25110285_F7_SUB       7'b0100000
`define ysyx_25110285_F7_SRA       7'b0100000
`define ysyx_25110285_F7_SRL       7'b0000000
//S
`define ysyx_25110285_F3_SB        3'b000
`define ysyx_25110285_F3_SH        3'b001
`define ysyx_25110285_F3_SW        3'b010
//B
`define ysyx_25110285_F3_BEQ       3'b000
`define ysyx_25110285_F3_BNE       3'b001
`define ysyx_25110285_F3_BLT       3'b100
`define ysyx_25110285_F3_BGE       3'b101
`define ysyx_25110285_F3_BGEU      3'b111
`define ysyx_25110285_F3_BLTU      3'b110

`define ysyx_25110285_REG_ADDR_WIDTH 4
`define ysyx_25110285_REG_DATA_WIDTH 32

`define ysyx_25110285_ALU_OP_ADD  4'b0000
`define ysyx_25110285_ALU_OP_SUB  4'b0001
`define ysyx_25110285_ALU_OP_SRL  4'b0010
`define ysyx_25110285_ALU_OP_SLL  4'b0011
`define ysyx_25110285_ALU_OP_SLTU 4'b0100
`define ysyx_25110285_ALU_OP_SLT  4'b0101
`define ysyx_25110285_ALU_OP_XOR  4'b0110
`define ysyx_25110285_ALU_OP_OR   4'b0111
`define ysyx_25110285_ALU_OP_AND  4'b1000
`define ysyx_25110285_ALU_OP_LUI  4'b1001
`define ysyx_25110285_ALU_OP_SRA  4'b1010

`define ysyx_25110285_WB_CSR     2'b11

`define ysyx_25110285_F3_CSRRW   3'b001 
`define ysyx_25110285_F3_CSRRS   3'b010
`define ysyx_25110285_F3_CSRRC   3'b011
`define ysyx_25110285_F3_CSRRWI  3'b101
`define ysyx_25110285_F3_CSRRSI  3'b110
`define ysyx_25110285_F3_CSRRCI  3'b111

`define ysyx_25110285_CSR_MCYCLE  12'hB00
`define ysyx_25110285_CSR_MCYCLEH 12'hB80

`define ysyx_25110285_CSR_MVENDORID 12'hF11
`define ysyx_25110285_CSR_MARCHID   12'hF12

`define ysyx_25110285_CSR_MTVEC   12'h305
`define ysyx_25110285_CSR_MEPC    12'h341
`define ysyx_25110285_CSR_MCAUSE  12'h342
`define ysyx_25110285_CSR_MSTATUS 12'h300

`define ysyx_25110285_CSR_MIE 12'h304
`define ysyx_25110285_CSR_MIP 12'h344

`define ysyx_25110285_CSR_IDX_NONE      4'd0
`define ysyx_25110285_CSR_IDX_MCYCLE    4'd1
`define ysyx_25110285_CSR_IDX_MCYCLEH   4'd2
`define ysyx_25110285_CSR_IDX_MVENDORID 4'd3
`define ysyx_25110285_CSR_IDX_MARCHID   4'd4
`define ysyx_25110285_CSR_IDX_MTVEC     4'd5
`define ysyx_25110285_CSR_IDX_MEPC      4'd6
`define ysyx_25110285_CSR_IDX_MCAUSE    4'd7
`define ysyx_25110285_CSR_IDX_MSTATUS   4'd8

`define ysyx_25110285_SRC1_RS1  2'b00
`define ysyx_25110285_SRC1_PC   2'b01
`define ysyx_25110285_SRC1_ZERO 2'b10

`define ysyx_25110285_SRC2_RS2  1'b0
`define ysyx_25110285_SRC2_IMM  1'b1

`endif
