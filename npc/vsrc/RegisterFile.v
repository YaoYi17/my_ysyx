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

  // RISC-V 通用寄存器 x1~x15 架构无复位值（x0 硬连线为 0），去复位可省去 480 个复位门
  always @(posedge clk) begin
    if (!rst && wen && (waddr != 0) && inst_valid) begin
      rf[waddr] <= wdata;
    end
  end
endmodule
