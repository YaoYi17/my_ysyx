`define OP_ADDI 7'b0010011 
`define OP_ADD  7'b0110011
`define OP_LUI  7'b0110111
`define OP_LW   7'b0000011
`define OP_LBU  7'b0000011
`define OP_SW   7'b0100011
`define OP_SB   7'b0100011
`define OP_JALR 7'b1100111

`define FUNCT_3_ADDI 3'b000
`define FUNCT_3_ADD  3'b000
`define FUNCT_3_LUI  3'b011
`define FUNCT_3_LW   3'b010
`define FUNCT_3_LBU  3'b100
`define FUNCT_3_SW   3'b010
`define FUNCT_3_SB   3'b000
`define FUNCT_3_JALR 3'b000

`define FUNCT_7_ADD  7'b0000000

`define REG_ADDR_WIDTH 5
`define REG_DATA_WIDTH 32

`define ALU_ADD 4'd0
`define ALU_LI  4'd1
