`include "defines.v"
`include "dpi.vh"

module sram #(
    parameter READ_ONLY = 0,
    parameter [3:0] LFSR_INIT = 4'b0001
)(
    input clk,
    input rst,

// 读请求ar
    input [31:0] araddr,
    input        arvalid,
    output       arready,

//读数据r
    output reg [31:0] rdata,
    output     [1:0]  rresp,
    output            rvalid,
    input             rready,

//写请求aw
    input [31:0] awaddr,
    input        awvalid,
    output       awready,

//写数据w
    input [31:0] wdata,
    input [3:0]  wstrb,
    input        wvalid,
    output       wready,

//写响应b
    output     [1:0]  bresp,
    output            bvalid,
    input             bready
);

    reg [3:0] lfsr;
    always @(posedge clk) begin
        if (rst) begin
            lfsr <= LFSR_INIT;
        end else begin
            lfsr <= {lfsr[2:0], lfsr[3] ^ lfsr[2]};
        end
    end 

//读通道状态机
    localparam R_IDLE = 2'b00;
    localparam R_BUSY = 2'b01;
    localparam R_RESP = 2'b10;

    reg [1:0] r_state;
    reg [3:0] r_dlay;
    reg [31:0] raddr_reg;

    assign arready = (r_state == R_IDLE);
    assign rvalid  = (r_state == R_RESP);
    assign rresp   = 2'b00;

    always @(posedge clk) begin
        if (rst) begin
            r_state <= R_IDLE;
            r_dlay <= 4'b0;
            raddr_reg <= 32'b0;
            rdata <= 32'b0;
        end else begin
            case (r_state)
                R_IDLE: begin
                    if (arvalid && arready) begin
                        raddr_reg <= araddr;
                        r_state <= R_BUSY;
                        r_dlay <= lfsr; 
                    end
                end
                R_BUSY: begin
                    if (r_dlay != 4'b0) begin
                        r_dlay <= r_dlay - 1;
                    end else begin
                         `ifndef SYNTHESIS
                        rdata <= pmem_read(raddr_reg);
                        `endif
                        r_state <= R_RESP;
                    end
                end
                R_RESP: begin
                    if (rvalid && rready) begin
                        r_state <= R_IDLE;
                    end
                end
                default: r_state <= R_IDLE;
            endcase
        end
    end 

//写通道状态机
    localparam W_IDLE = 2'b00;
    localparam W_BUSY = 2'b01;
    localparam W_RESP = 2'b10;

    reg [1:0]  w_state;
    reg [3:0]  w_dlay;
    reg [31:0] awaddr_reg;
    reg [31:0] wdata_reg;
    reg [3:0]  wstrb_reg;
    reg        aw_got;
    reg        w_got;

    assign awready = !rst && (READ_ONLY == 0) && (w_state == W_IDLE) && !aw_got;
    assign wready  = !rst && (READ_ONLY == 0) && (w_state == W_IDLE) && !w_got;
    assign bvalid  = (w_state == W_RESP);
    assign bresp   = 2'b00;

    wire aw_fire = awvalid && awready;
    wire w_fire  = wvalid && wready;

    always @(posedge clk) begin
        if (rst) begin
            w_state    <= W_IDLE;
            w_dlay     <= 4'b0;
            awaddr_reg <= 32'b0;
            wdata_reg  <= 32'b0;
            wstrb_reg  <= 4'b0;
            aw_got     <= 1'b0;
            w_got      <= 1'b0;
        end else begin 
            case (w_state)
                W_IDLE: begin
                    if(aw_fire) begin
                        awaddr_reg <= awaddr;
                        aw_got     <= 1'b1;
                    end
                    if(w_fire) begin
                        wdata_reg <= wdata;
                        wstrb_reg <= wstrb;
                        w_got     <= 1'b1;
                    end
                    if((aw_got || aw_fire) && (w_got || w_fire)) begin
                        aw_got <= 1'b0;
                        w_got  <= 1'b0;
                        w_state <= W_BUSY;
                        w_dlay  <= {lfsr[1:0], lfsr[3:2]}; 
                    end
                end
                W_BUSY: begin
                    if (w_dlay != 4'b0) begin
                        w_dlay <= w_dlay - 1;
                    end else begin
                        `ifndef SYNTHESIS
                        pmem_write(awaddr_reg, wdata_reg, {4'b0, wstrb_reg});
                        `endif
                        w_state <= W_RESP;
                    end
                end
                W_RESP: begin
                    if (bvalid && bready) begin
                        w_state <= W_IDLE;
                    end
                end
                default: w_state <= W_IDLE;
            endcase
        end
    end

    `ifndef SYNTHESIS
    always @(posedge clk) begin
        if (!rst && (READ_ONLY != 0)) begin
            assert(!awvalid && !wvalid && !bready);
        end
    end
    `endif

endmodule
