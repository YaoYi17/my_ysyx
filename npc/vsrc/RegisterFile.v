module RegisterFile (
  input clk,
  input rst,
  input [31:0] wdata,
  input [4:0] waddr,
  input wen,

  input  [4:0] raddr1,
  input  [4:0] raddr2,
  output [31:0] rdata1,
  output [31:0] rdata2
);
  reg [31:0] rf [31:0];

  assign rdata1 = (raddr1 == 5'b0) ? 32'b0 : ((wen && (waddr == raddr1))) ? wdata : rf[raddr1];
  assign rdata2 = (raddr2 == 5'b0) ? 32'b0 : ((wen && (waddr == raddr2))) ? wdata : rf[raddr2]; 

  integer i;
  always @(posedge clk) begin
    if(rst)begin
      for(i = 0; i < 32; i = i + 1) begin
        rf[i] <= 32'b0;
      end
    end else if (wen && (waddr != 5'b0)) begin
      rf[waddr] <= wdata;
    end
  end

endmodule
