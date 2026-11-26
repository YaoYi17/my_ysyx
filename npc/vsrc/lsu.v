`include "defines.v"
`include "dpi.vh"

module lsu(
    input clk,
    input rst,
    input [31:0] addr,
    input [31:0] wdata_in,
    input [2:0] mem_type, //0:word, 1:half, 2:byte
    input mem_we,
    input mem_re,

    input inst_valid,

    output reg [31:0] mem_rdata
);
    //wire [31:0] raw_rdata = mem_re ? pmem_read(addr) : 32'b0;

    wire [31:0] raw_rdata;

    always @(*) begin
        reg [15: 0] half_data;
        reg [7: 0] byte_data;
        mem_rdata = raw_rdata;
        half_data = 16'b0;
        byte_data = 8'b0;

        case(mem_type)
            `MEM_TYPE_WORD: mem_rdata = raw_rdata;

            `MEM_TYPE_HALF,`MEM_TYPE_HALF_U: begin
                half_data = addr[1] ? raw_rdata[31:16] : raw_rdata[15:0];
                mem_rdata = (mem_type == `MEM_TYPE_HALF)
                          ? {{16{half_data[15]}}, half_data}
                          : {16'b0, half_data};
            end
            `MEM_TYPE_BYTE,`MEM_TYPE_BYTE_U: begin
                case(addr[1:0])
                    2'b00: byte_data = raw_rdata[7:0];
                    2'b01: byte_data = raw_rdata[15:8];
                    2'b10: byte_data = raw_rdata[23:16];
                    2'b11: byte_data = raw_rdata[31:24];
                    default: byte_data = 8'b0;
                endcase
                mem_rdata = (mem_type == `MEM_TYPE_BYTE)
                          ? {{24{byte_data[7]}}, byte_data}
                          : {24'b0, byte_data};
            end

            default: mem_rdata = raw_rdata;
        endcase
    end

    // 写内存：生成掩码和数据
    reg [3:0]  wmask;
    reg [31:0] wdata;
    always @(*) begin
        wmask = 4'b0000;
        wdata = 32'd0;
        if (mem_we) begin
            case(mem_type)
                `MEM_TYPE_WORD: begin
                    wmask = 4'b1111;
                    wdata = wdata_in;
                end
                `MEM_TYPE_HALF: begin
                    wmask = (addr[1] ? 4'b1100 : 4'b0011);
                    wdata = {wdata_in[15:0], wdata_in[15:0]};
                end
                `MEM_TYPE_BYTE: begin
                    wmask = 4'b0001 << addr[1:0];
                    wdata = {4{wdata_in[7:0]}};
                end
                default:;
            endcase
        end
    end

    // 写内存
    `ifdef SYNTHESIS
        wire [31:0] raw_rdata;
        sram dmem(
            .clk(clk),
            .rst(rst),
            .raddr(addr[9:2]),
            .rdata(raw_rdata),
            .wen(mem_we),
            .waddr(addr[9:2]),
            .wdata(wdata),
            .wmask(wmask)
        );
    `else
        assign [31:0] raw_rdata = (mem_re && inst_valid) ? pmem_read(addr) : 32'b0;
        always @(posedge clk) begin
            if (!rst) begin
                if(mem_we && inst_valid)
                    pmem_write(addr, wdata, {4'b0, wmask});
                if((mem_we || mem_re) && inst_valid)
                    trace_mem(mem_we, addr, mem_we ? wdata : mem_rdata, {29'b0,mem_type});
            end
        end
    `endif

endmodule
