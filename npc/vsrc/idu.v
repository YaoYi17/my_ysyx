module idu(
    input  [31:0] inst,
    input  [31:0] rs1_data, 
    input  [31:0] rs2_data,
    output [4:0]  rs1_addr, 
    output [4:0]  rs2_addr,
    output [4:0]  rd_addr,
    output reg [31:0] imm,
    //output reg [3:0] alu_op,
    output reg reg_write_en,
    output reg [31:0] alu_in1,
    output reg [31:0] alu_in2,
    output reg pc_src,
    output reg [1:0]wb_src,         // 0: ALU, 1: PC+4, 2: MEM
    output reg mem_write_en,
    output reg mem_read_en,
    output reg [2:0] mem_type       // 0: word, 1: half, 2: byte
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
        //alu_op = 4'd0;      // 0: ADD
        alu_in1 = rs1_data;
        alu_in2 = 32'b0;
        pc_src = 1'b0;
        wb_src = 2'b0;
        mem_write_en = 1'b0;
        mem_read_en = 1'b0;
        mem_type = 3'b0;

        case(opcode)
            //addi
            7'b0010011 :begin 
                if (funct3 == 3'b000)begin
                    imm = {{20{inst[31]}},inst[31:20]};
                    //alu_op = 4'd0;
                    reg_write_en = 1'b1;
                    alu_in1 = rs1_data;
                    alu_in2 = imm + 32'd1;
                    wb_src = 2'b0;
                end
            end
            //jalr
            7'b1100111:begin
                if(funct3 == 3'b000)begin
                    pc_src = 1'b1;
                    wb_src = 2'b1;
                    reg_write_en = 1'b1;
                    imm = {{20{inst[31]}},inst[31:20]};
                    alu_in1 = rs1_data;
                    alu_in2 = imm;
                end
            end
            //ebreak
            7'b1110011:begin
                if(inst == 32'h00100073) begin
                    set_npc_state(0);
                end
            end
            //add
            7'b0110011:begin
                if(funct3 == 3'b000 && funct7 == 7'b0000000)begin
                    reg_write_en = 1'b1;
                    //alu_op = 4'd0;
                    alu_in1 = rs1_data;
                    alu_in2 = rs2_data;
                    wb_src = 2'b0;
                end 
            end
            //lui
            7'b0110111:begin
                imm = {inst[31:12], 12'b0};
                reg_write_en = 1'b1;
                alu_in1 = 32'b0;
                alu_in2 = imm;
                wb_src = 2'b0;
            end
            //lw
            7'b0000011:begin
                imm = {{20{inst[31]}},inst[31:20]}; 
                alu_in1 = rs1_data;
                alu_in2 = imm;

                case(funct3)
                3'b010:begin
                    reg_write_en = 1'b1;
                    mem_read_en = 1'b1;
                    mem_type = 3'd0;
                    wb_src = 2'b10;
                end
                3'b100:begin
                    reg_write_en = 1'b1;
                    mem_read_en = 1'b1;
                    mem_type = 3'd2;
                    wb_src = 2'b10;
                end
                default:;
                endcase
            end
            7'b0100011:begin 
            imm = {{20{inst[31]}},inst[31:25],inst[11:7]};
            alu_in1 = rs1_data;
            alu_in2 = imm;

            case(funct3)
            3'b000:begin    //sb
                mem_write_en = 1'b1;
                mem_type = 3'd2;
            end
            3'b010:begin    //sw
                mem_write_en = 1'b1;
                mem_type = 3'd0;
            end
            default:;
            endcase
            end
            default:;
        endcase
    end
endmodule
