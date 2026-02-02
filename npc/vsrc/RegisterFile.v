module RegisterFile (
  input clk,
  input [31:0] wdata,
  input [4:0] waddr,
  input wen,

  input  [4:0] raddr1,
  input  [4:0] raddr2,
  output [31:0] rdata1,
  output [31:0] rdata2,
  output [31:0] rf_debug [31:0]
);
  reg [31:0] rf [15:0];

  assign rdata1 = (raddr1 == 5'b0) ? 32'b0 : rf[raddr1];
  assign rdata2 = (raddr2 == 5'b0) ? 32'b0 : rf[raddr2]; 

  assign rf_debug = rf;

  always @(posedge clk) begin
    if (wen && (waddr != 0)) begin
      rf[waddr] <= wdata;
    end
  end
endmodule
