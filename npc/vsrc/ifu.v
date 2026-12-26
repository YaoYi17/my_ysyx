`include "defines.v"
`include "dpi.vh"
//import "DPI-C" function int  pmem_read(input int raddr);

module ysyx_25110285_ifu(

    input clk,
    input rst,

    output [31:0] ifu_pc,
    output [31:0] ifu_inst,
    output        ifu_fault,
    output        ifu_pred_taken,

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

    output [2:0] arsize,
    output [2:0] awsize,

    output out_valid,
    input  out_ready,

    input flush,
    input [31:0]redirect_pc
);

    assign arsize = 3'b010; 
    assign awsize = 3'b000; 

    localparam IFU_IDLE = 1'b0;
    localparam IFU_BUSY = 1'b1;
    //localparam IFU_EXEC   = 2'b10;

    reg state;
    reg drop_resp;
    reg [31:0] pc_reg;
    //reg [31:0] inst_reg;

    assign ifu_pc = pc_reg;

    assign ifu_fault = (rresp == 2'b00) ? 1'b0 : 1'b1; 
    assign ifu_inst  = (ifu_fault == 1'b1) ? 32'h0000_0013 : rdata;

    //分支预测
    wire [6:0]  pre_opcode  = ifu_inst[6:0];
    wire        pre_is_jal  = (pre_opcode == `ysyx_25110285_OP_J);
    wire        pre_is_br   = (pre_opcode == `ysyx_25110285_OP_B);
    wire [31:0] pre_b_imm   = {{19{ifu_inst[31]}}, ifu_inst[31], ifu_inst[7], ifu_inst[30:25], ifu_inst[11:8], 1'b0};
    wire [31:0] pre_j_imm   = {{11{ifu_inst[31]}}, ifu_inst[31], ifu_inst[19:12], ifu_inst[20], ifu_inst[30:21], 1'b0};
    wire [31:0] pred_target = pc_reg + (pre_is_jal ? pre_j_imm : pre_b_imm);

    assign ifu_pred_taken = pre_is_jal || (pre_is_br && ifu_inst[31]); 

    assign awaddr  = 32'b0;
    assign awvalid = 1'b0;
    assign wdata   = 32'b0;
    assign wstrb   = 4'b0;
    assign wvalid  = 1'b0;
    assign bready  = 1'b0;

    assign araddr   = pc_reg;
    assign arvalid  = !rst && (state == IFU_IDLE);
    assign rready   = !rst && (state == IFU_BUSY) && (out_ready  || drop_resp || flush);
    wire   get_inst = !rst && (state == IFU_BUSY) && rvalid;
    assign out_valid = get_inst && !drop_resp;

    wire [31:0] pc_plus4 = pc_reg + 32'd4;

    always @(posedge clk) begin
        if (rst) begin
            pc_reg <= `ysyx_25110285_RESET_PC;
            //ifu_fault <= 1'b0;
            state <= IFU_IDLE;
            drop_resp <= 1'b0;
        end else begin
            case (state)
                IFU_IDLE: begin
                     if(arvalid && arready) begin
                        if (flush) begin
                            drop_resp <= 1'b1;
                            pc_reg <= redirect_pc;
                            state <= IFU_BUSY;
                        end else begin
                            drop_resp <= 1'b0;
                            state <= IFU_BUSY;
                        end 
                     end else if (flush) begin
                        drop_resp <= 1'b0;
                        pc_reg <= redirect_pc;
                        state <= IFU_IDLE;
                     end
                end
                IFU_BUSY: begin 
                    if(rvalid && rready) begin
                        if (flush) begin
                            drop_resp <= 1'b0;
                            pc_reg <= redirect_pc;
                            state <= IFU_IDLE;
                        end else if (drop_resp) begin
                            drop_resp <= 1'b0;
                            state     <= IFU_IDLE;
                        end else begin
                            pc_reg <= ifu_pred_taken ? pred_target : pc_plus4;
                            state  <= IFU_IDLE;
                        end
                    end else if (flush) begin
                        drop_resp <= 1'b1;
                        pc_reg    <= redirect_pc;
                        state     <= IFU_BUSY;
                    end
                end
                default: begin
                    pc_reg <= 32'h2000_0000;
                    //inst_reg <= 32'h0000_0013;
                    //ifu_fault <= 1'b0;
                    state <= IFU_IDLE;
                    drop_resp <= 1'b0;
                end
            endcase
        end
    end

    `ifdef NPC_DPI
    always @(posedge clk) begin
        if (!rst) begin
            if (rvalid && rready && (rresp != 2'b00)) begin
                $display("\033[1;31m[Access Fault] IFU fetch error at pc = 0x%08x, rresp = %b\033[0m", pc_reg, rresp);
            end
            `ifdef NPC_PERF
            perf_ifu_tick(
                {31'b0, state},
                arvalid && arready,
                rvalid && rready,
                drop_resp || flush,
                rvalid,
                pc_reg
            );
            `endif
        end
    end
    `endif

/*
    `ifndef SYNTHESIS
    always @(posedge clk) begin
        if (!rst && rvalid && rready && (rresp != 2'b00)) begin
            $display("\033[1;31m[Access Fault] IFU fetch error at pc = 0x%08x, rresp = %b\033[0m", pc_reg, rresp);
        end
    end
    `endif
*/

    // 消除 Verilator -Wall 未使用输入告警
    wire _unused_ok = &{1'b0, rresp, awready, wready, bresp, bvalid};

endmodule
