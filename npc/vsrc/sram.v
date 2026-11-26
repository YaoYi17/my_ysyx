module sram(
    input clk,
    input rst,
    input [7:0] raddr,
    output [31:0] rdata,
    input wen,
    input [7:0] waddr,
    input [31:0] wdata,
    input [3:0] wmask
);
    reg [31:0] mem [0:255]; // 256 x 32-bit SRAM

    assign rdata = mem[raddr];

    always @(posedge clk) begin
        if(!rst && wen) begin
            if(wmask[0]) mem[waddr][7:0]   <= wdata[7:0];
            if(wmask[1]) mem[waddr][15:8]  <= wdata[15:8];
            if(wmask[2]) mem[waddr][23:16] <= wdata[23:16];
            if(wmask[3]) mem[waddr][31:24] <= wdata[31:24];
        end
    end
endmodule
