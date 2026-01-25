module idu(
    input  [31:0] inst,
    input  [31:0] rs1_data, 
    input  [31:0] rs2_data,
    output [4:0]  rs1_addr, 
    output [4:0]  rs2_addr,
    output [4:0]  rd_addr,
    output reg [31:0] imm,
    output reg [3:0] alu_op,
    output reg reg_write_en,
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

    import "DPI-C" function void set_npc_state(input int state);
        

    always @* begin
        imm = 32'b0;
        reg_write_en = 1'b0;
        alu_op = 4'd0;
        alu_in1 = rs1_data;
        alu_in2 = 32'b0;
        pc_src = 1'b0;
        wb_src = 1'b0;

        case(opcode)
            7'b0010011 :begin 
                if (funct3 == 3'b000)begin
                    imm = {{20{inst[31]}},inst[31:20]};
                    alu_op = 4'd0;
                    reg_write_en = 1'b1;
                    alu_in1 = rs1_data;
                    alu_in2 = imm;
                    wb_src = 1'b0;
                end
            end
            7'b1100111:begin
                if(funct3 == 3'b000)begin
                    pc_src = 1'b1;
                    wb_src = 1'b1;
                    reg_write_en = 1'b1;
                    imm = {{20{inst[31]}},inst[31:20]};
                    alu_in1 = rs1_data;
                    alu_in2 = imm;
                end
            end
            7'b1110011:begin
                if(inst == 32'h00100073) set_npc_state(0);
            end
            default:;
        endcase
    end
endmodule
