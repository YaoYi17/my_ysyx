import "DPI-C" function int pmem_read(input int raddr);
import "DPI-C" function void pmem_write(input int waddr, input int wdata, input [3:0] wmask);

module top(
    input clk,
    input rst,
    output [31:0] pc,

    output  pc_src_debug,
    output [31:0] rs1_data_debug,
    output [31:0] a0_debug  // 添加 a0 调试输出
); 
    reg  [31:0] pc_reg;
    wire [4:0]  rs1_addr, rs2_addr, rd_addr;
    wire [31:0] rs1_data, rs2_data, imm;
    wire [31:0] alu_in1, alu_in2, alu_res;
    wire [3:0]  alu_op;
    wire        reg_write_en;
    wire        pc_src; //1 跳转 , 0 PC+4
    wire [1:0]  wb_src; //1 写回 PC+4 , 0 写回 ALU 结果

    wire [31:0] mem_addr;
    wire [31:0] mem_wdata;
    wire        mem_we;
    wire [2:0]  mem_type; //0:word, 1:half, 2:byte
    wire        mem_re;
    
    wire [31:0] pc_plus4    = pc_reg + 4;
    wire [31:0] jalr_target = (rs1_data + imm) & 32'hfffffffe;
    wire [31:0] next_pc;

    assign next_pc     = pc_src ? jalr_target : pc_plus4;

    always @(posedge clk) begin
        if (rst) begin
            pc_reg <= 32'h80000000;
        end else begin
            pc_reg <= next_pc;
        end
    end

    assign pc = pc_reg;
    wire [31:0] inst;
    assign inst = pmem_read(pc_reg);

    idu my_idu(
        .inst(inst),
        .rs1_data(rs1_data),
        .rs2_data(rs2_data),
        .rs1_addr(rs1_addr),
        .rs2_addr(rs2_addr),
        .rd_addr(rd_addr),
        .imm(imm),
        .alu_op(alu_op),
        .reg_write_en(reg_write_en),
        .alu_in1(alu_in1),
        .alu_in2(alu_in2),
        .pc_src(pc_src),
        .wb_src(wb_src),
        .mem_write_en(mem_we),
        .mem_read_en(mem_re),
        .mem_type(mem_type)
    );

    assign alu_res = alu_in1 + alu_in2;

    // 内存访问 
    wire [31:0] raw_rdata = mem_re ? pmem_read(alu_res) : 32'b0;
    reg [31:0] mem_rdata;

    always @(*) begin
        case(mem_type)
            3'd0: mem_rdata = raw_rdata;
            3'd1: begin
                if (alu_res[1:0] == 2'b00)
                    mem_rdata = {{16{raw_rdata[15]}}, raw_rdata[15:0]};
                else
                    mem_rdata = {{16{raw_rdata[31]}}, raw_rdata[31:16]};
            end
            3'd2: begin
                case(alu_res[1:0])
                    2'b00: mem_rdata = {24'b0, raw_rdata[7:0]};
                    2'b01: mem_rdata = {24'b0, raw_rdata[15:8]};
                    2'b10: mem_rdata = {24'b0, raw_rdata[23:16]};
                    2'b11: mem_rdata = {24'b0, raw_rdata[31:24]};
                    default: mem_rdata = 32'b0;
                endcase
            end
            default: mem_rdata = 32'b0;
        endcase
    end

    reg [3:0] wmask;
    reg [31:0] wdata;

    always @(*)begin
        if(mem_we) begin
            case(mem_type)
                3'd0: begin
                    wmask = 4'b1111;
                    wdata = rs2_data;
                end
                3'd1: begin
                    wmask = 4'b0011 << alu_res[1:0];
                    wdata = {2{rs2_data[15:0]}};
                end
                3'd2: begin
                    wmask = 4'b0001 << alu_res[1:0];
                    wdata = {4{rs2_data[7:0]}};
                end
                default: begin
                    wmask = 4'b0000;
                    wdata = 32'd0;
                end
            endcase
        end else begin
            wmask = 4'b0000;
            wdata = 32'd0;
        end
    end

    always @(negedge clk) begin
        if (!rst && mem_we) begin
            pmem_write(alu_res, wdata, wmask);
        end
    end

    reg [31:0] final_wb_data;

    reg [31:0] wb_pc_plus4;


    always @(*) begin
        case(wb_src)
            2'b00:begin
                final_wb_data = alu_res;
            end
            2'b01:begin
                final_wb_data = pc_plus4;
            end
            2'b10:begin
                final_wb_data = mem_rdata;
            end
            default: begin
                final_wb_data = alu_res;
            end
        endcase
    end

    RegisterFile my_rf(
        .clk(clk),
        .rst(rst),
        .wdata(final_wb_data),
        .waddr(rd_addr),
        .wen(reg_write_en),
        .raddr1(rs1_addr),
        .raddr2(rs2_addr),
        .rdata1(rs1_data),
        .rdata2(rs2_data)
    );

    assign pc_src_debug = pc_src;
    assign rs1_data_debug = rs1_data;
   

    assign a0_debug = my_rf.rf[5'd10];  // a0 对应寄存器 x10
    
    always @(posedge clk) begin
    if (!rst) begin
        // 当发生跳转时，打印关键数据
        if (pc_src) begin
            $display("[JUMP DEBUG] PC=0x%h, rs1_data=0x%h, imm=0x%h, target=0x%h", 
                     pc_reg, rs1_data, imm, jalr_target);
        end
        // 当执行 LW 指令（假设 wb_src == 2'b10 是 Load）
        if (wb_src == 2'b10) begin
            $display("[LOAD DEBUG] PC=0x%h, Addr=0x%h, RawData=0x%h, FinalData=0x%h", 
                     pc_reg, alu_res, raw_rdata, final_wb_data);
        end
    end
end
    always @(posedge clk) begin
    if (!rst) begin
        // 监控所有往内存写入的操作
        if (mem_we) begin
            $display("[MEM_WRITE] PC=0x%h, Addr=0x%h, Data=0x%h, Mask=0x%b", 
                     pc_reg, alu_res, wdata, wmask);
        end
        // 专门监控导致崩溃的那个地址
        if (alu_res == 32'h800f1fd4) begin
            $display("[WATCHPOINT] Accessing Target Addr! WE=%b, DataIn=0x%h, DataOut=0x%h", 
                     mem_we, wdata, raw_rdata);
        end
    end
end
endmodule
