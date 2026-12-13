`include "defines.v"
`include "dpi.vh"
//import "DPI-C" function int  pmem_read(input int raddr);

module ifu(

    input clk,
    input rst,
    input pc_src,
    input [31:0] jalr_target,
    input exc_taken,
    input mret_taken,
    input [31:0] csr_mtvec,
    input [31:0] csr_mepc,

    input         inst_done,

    output [31:0] pc,
    output [31:0] ifu_inst,
    output [31:0] next_pc,
    
    output        exec_valid,

    output reg ifu_fault,
/*
    //请求通道 IFU -> IROM
    output [31:0] addr,
    output        addr_valid,
    input         addr_ready,

    //响应通道 IROM -> IFU
    input [31:0]  inst,
    input         inst_valid,
    output        inst_ready
*/
//ar读地址
    output [31:0] araddr,
    output        arvalid,
    input         arready,

//r读数据
    input [31:0]  rdata,
    input  [1:0]  rresp,
    input         rvalid,
    output        rready,

//aw写地址
    output [31:0] awaddr,
    output        awvalid,
    input         awready,

//w写数据
    output [31:0] wdata,
    output [3:0]  wstrb,
    output        wvalid,
    input         wready,

//b写响应
    input  [1:0]  bresp,
    input         bvalid,
    output        bready,

    //input intr_taken,
    //output [31:0] intr_epc
    
    output [2:0] arsize,
    output [2:0] awsize
);

    assign arsize = 3'b010; 
    assign awsize = 3'b000; 

    localparam IFU_IDLE   = 2'b00;
    localparam IFU_WAIT_R = 2'b01;
    localparam IFU_EXEC   = 2'b10;

    reg [1:0] state;
    reg [31:0] pc_reg;
    reg [31:0] inst_reg;

    assign pc = pc_reg;
    assign exec_valid = (state == IFU_EXEC);
    assign ifu_inst = exec_valid ? inst_reg : 32'h0000_0013;

    assign awaddr = 32'b0;
    assign awvalid = 1'b0;
    assign wdata = 32'b0;
    assign wstrb = 4'b0;
    assign wvalid = 1'b0;
    assign bready = 1'b0;

    assign araddr = pc_reg;
    assign arvalid = !rst && (state == IFU_IDLE);
    assign rready = !rst && (state == IFU_WAIT_R);
    
    always @(posedge clk) begin
        if (rst) begin
            pc_reg <= 32'h3000_0000;
            inst_reg <= 32'h0000_0013;
            ifu_fault <= 1'b0;
            state <= IFU_IDLE;
        end else begin
            case (state)
                IFU_IDLE: begin
                    if(arvalid && arready) begin
                        state <= IFU_WAIT_R;
                    end
                end
                IFU_WAIT_R: begin
                    if(rvalid && rready) begin
                        if (rresp != 2'b00) begin
                            inst_reg <= 32'h0000_0013;
                            ifu_fault <= 1'b1;
                        end else begin
                            inst_reg <= rdata;
                            ifu_fault <= 1'b0;
                        end
                        state <= IFU_EXEC;
                    end
                end
                IFU_EXEC: begin
                    if(inst_done) begin
                        pc_reg <= next_pc;
                        ifu_fault <= 1'b0;
                        state <= IFU_IDLE;
                    end
                end
                default: begin
                    pc_reg <= 32'h2000_0000;
                    inst_reg <= 32'h0000_0013;
                    ifu_fault <= 1'b0;
                    state <= IFU_IDLE;
                end
            endcase
        end
    end

    `ifndef SYNTHESIS
    always @(posedge clk) begin
        if (!rst) begin
            if (rvalid && rready && (rresp != 2'b00)) begin
                $display("\033[1;31m[Access Fault] IFU fetch error at pc = 0x%08x, rresp = %b\033[0m", pc_reg, rresp);
            end
            perf_ifu_tick(
                {30'b0, state},
                arvalid && arready,
                rvalid && rready,
                inst_done,
                inst_reg,
                pc_reg
            );
        end
    end
    `endif

    wire [31:0] pc_plus4 = pc_reg + 32'd4;

    // ---- next_pc优先级（异常 > mret > 跳转 > 顺序）----
    assign next_pc = (exc_taken) ? csr_mtvec :
                 (mret_taken)  ? csr_mepc  :
                 (pc_src)      ? jalr_target : pc_plus4;


    `ifndef SYNTHESIS
    always @(posedge clk) begin
        if (!rst && rvalid && rready && (rresp != 2'b00)) begin
            $display("\033[1;31m[Access Fault] IFU fetch error at pc = 0x%08x, rresp = %b\033[0m", pc_reg, rresp);
        end
    end
    `endif

    // 消除 Verilator -Wall 未使用输入告警
    wire _unused_ok = &{1'b0, rresp, awready, wready, bresp, bvalid};

endmodule
