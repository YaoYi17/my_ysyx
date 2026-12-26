module ysyx_25110285_RegisterFile (

  `ifdef NPC_DPI
    output [31:0] gpr [15:0],
  `endif
  
  input clk,
  input rst,
  input [31:0] wdata,
  input [3:0] waddr,
  input wen,

  input  [3:0] raddr1,
  input  [3:0] raddr2,

  input inst_valid,

  output [31:0] rdata1,
  output [31:0] rdata2
);
  reg [31:0] rf [15:0];

  assign rdata1 = (raddr1 == 4'b0) ? 32'b0 : rf[raddr1];
  assign rdata2 = (raddr2 == 4'b0) ? 32'b0 : rf[raddr2]; 


  `ifdef NPC_DPI
      assign gpr = rf;
  `endif

  integer i;
  always @(posedge clk) begin
    if (rst) begin
      for (i = 0 ; i < 16 ; i = i + 1)
       rf[i] <= 32'b0;
    end else if (wen && (waddr != 0) && inst_valid) begin
      rf[waddr] <= wdata;
    end
  end
endmodule
