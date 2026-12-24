`ifdef NPC_SIM
`define RESET_PC 32'h8000_0000
`else
`define RESET_PC 32'h3000_0000
`endif

`ifndef ICACHE_OFFSET_WIDTH
`define ICACHE_OFFSET_WIDTH 4
`endif

`ifndef ICACHE_INDEX_WIDTH
`define ICACHE_INDEX_WIDTH 4
`endif

`define MEM_TYPE_WORD 3'b000
`define MEM_TYPE_HALF 3'b001
`define MEM_TYPE_BYTE 3'b010
`define MEM_TYPE_BYTE_U 3'b011
`define MEM_TYPE_HALF_U 3'b100

`define WB_ALU 2'b00
`define WB_PC  2'b01
`define WB_MEM 2'b10

`define OP_I_IMM    7'b0010011  // ADDI, XORI, ANDI, ORI, SLLI, SLTI, SLTIU, SRLI, SRAI
`define OP_I_LOAD   7'b0000011  // LW, LB, LBU, LH, LHU
`define OP_I_JALR   7'b1100111  // JALR
`define OP_R        7'b0110011  // ADD, SUB, SLT, XOR, OR, SLL, SRA, SRL, AND, SLTU
`define OP_S        7'b0100011  // SW, SH, SB
`define OP_U_LUI    7'b0110111  // LUI 
`define OP_U_AUIPC  7'b0010111  // AUIPC
`define OP_J        7'b1101111  // JAL
`define OP_B        7'b1100011  // BEQ, BNE, BLT, BGE, BLTU, BGEU
`define OP_SYSEMTE  7'b1110011  // ebreak, ecall

`define OP_FENCE    7'b0001111
`define F3_FENCE_I  3'b001
//I_IMM
`define F3_ADDI      3'b000
`define F3_XORI      3'b100
`define F3_ANDI      3'b111
`define F3_SR        3'b101
`define F3_SLLI      3'b001
`define F3_ORI       3'b110
`define F3_SLTI      3'b010
`define F3_SLTIU     3'b011
`define F6_SRAI      6'b010000
`define F6_SRLI      6'b000000
`define F7_SLLI      7'b0000000
//I_LOAD
`define F3_LB        3'b000
`define F3_LH        3'b001
`define F3_LW        3'b010
`define F3_LBU       3'b100
`define F3_LHU       3'b101
//I_JALR
`define F3_JALR      3'b000
//R
`define F3_ADD_SUB   3'b000
`define F3_AND       3'b111
`define F3_OR        3'b110
`define F3_SLL       3'b001
`define F3_SLT       3'b010
`define F3_SLTU      3'b011
`define F3_SRA_SRL   3'b101
`define F3_XOR       3'b100
`define F7_ADD       7'b0000000
`define F7_SUB       7'b0100000
`define F7_SRA       7'b0100000
`define F7_SRL       7'b0000000
//S
`define F3_SB        3'b000
`define F3_SH        3'b001
`define F3_SW        3'b010
//B
`define F3_BEQ       3'b000
`define F3_BNE       3'b001
`define F3_BLT       3'b100
`define F3_BGE       3'b101
`define F3_BGEU      3'b111
`define F3_BLTU      3'b110

`define REG_ADDR_WIDTH 4
`define REG_DATA_WIDTH 32

`define ALU_OP_ADD  4'b0000
`define ALU_OP_SUB  4'b0001
`define ALU_OP_SRL  4'b0010
`define ALU_OP_SLL  4'b0011
`define ALU_OP_SLTU 4'b0100
`define ALU_OP_SLT  4'b0101
`define ALU_OP_XOR  4'b0110
`define ALU_OP_OR   4'b0111
`define ALU_OP_AND  4'b1000
`define ALU_OP_LUI  4'b1001
`define ALU_OP_SRA  4'b1010

`define WB_CSR     2'b11

`define F3_CSRRW   3'b001 
`define F3_CSRRS   3'b010
`define F3_CSRRC   3'b011
`define F3_CSRRWI  3'b101
`define F3_CSRRSI  3'b110
`define F3_CSRRCI  3'b111

`define CSR_MCYCLE  12'hB00
`define CSR_MCYCLEH 12'hB80

`define CSR_MVENDORID 12'hF11
`define CSR_MARCHID   12'hF12

`define CSR_MTVEC   12'h305
`define CSR_MEPC    12'h341
`define CSR_MCAUSE  12'h342
`define CSR_MSTATUS 12'h300

`define CSR_MIE 12'h304
`define CSR_MIP 12'h344

`define SRC1_RS1  2'b00
`define SRC1_PC   2'b01
`define SRC1_ZERO 2'b10

`define SRC2_RS2  1'b0
`define SRC2_IMM  1'b1
