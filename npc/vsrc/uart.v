module uart (
    input         clk,
    input         rst,

    input  [31:0] araddr,
    input         arvalid,
    output        arready,
    output reg [31:0] rdata,
    output [1:0]  rresp,
    output        rvalid,
    input         rready,

    input  [31:0] awaddr,
    input         awvalid,
    output        awready,
    input  [31:0] wdata,
    input  [3:0]  wstrb,
    input         wvalid,
    output        wready,
    output [1:0]  bresp,
    output        bvalid,
    input         bready
);
    `ifndef SYNTHESIS
    import "DPI-C" function void uart_putc(input int ch);
    `endif

    wire _unused_ok = &{1'b0, araddr[31:3], wstrb};

    reg [7:0] lcr, scr, dll, dlm;

    // ---- 读通道 ----
    reg r_pending;
    assign arready = !rst && !r_pending;
    assign rvalid  = !rst &&  r_pending;
    assign rresp   = 2'b00; // OKAY

    always @(posedge clk) begin
        if (rst) begin
            r_pending <= 1'b0;
            rdata     <= 32'b0;
        end else if (!r_pending) begin
            if (arvalid) begin
                r_pending <= 1'b1;
                case (araddr[2:0])
                    3'd0:    rdata <= lcr[7] ? {4{dll}} : 32'b0;
                    3'd1:    rdata <= lcr[7] ? {4{dlm}} : 32'b0;
                    3'd3:    rdata <= {4{lcr}};
                    3'd5:    rdata <= 32'h6060_6060; // LSR: 发送空闲就绪
                    3'd7:    rdata <= {4{scr}};
                    default: rdata <= 32'b0;
                endcase
            end
        end else if (rready) begin
            r_pending <= 1'b0;
        end
    end

    // ---- 写通道（AW/W 独立握手） ----
    reg        aw_got, w_got, b_pending;
    reg [31:0] awaddr_q, wdata_q;

    wire aw_fire = awvalid && awready;
    wire w_fire  = wvalid  && wready;

    assign awready = !rst && !aw_got && !b_pending;
    assign wready  = !rst && !w_got  && !b_pending;
    assign bvalid  = !rst &&  b_pending;
    assign bresp   = 2'b00; // OKAY

    always @(posedge clk) begin
        if (rst) begin
            aw_got    <= 1'b0;
            w_got     <= 1'b0;
            b_pending <= 1'b0;
            awaddr_q  <= 32'b0;
            wdata_q   <= 32'b0;
        end else if (!b_pending) begin
            if (aw_fire) begin awaddr_q <= awaddr; aw_got <= 1'b1; end
            if (w_fire)  begin wdata_q  <= wdata;  w_got  <= 1'b1; end
            if ((aw_got || aw_fire) && (w_got || w_fire)) begin
                aw_got    <= 1'b0;
                w_got     <= 1'b0;
                b_pending <= 1'b1;
            end
        end else if (bready) begin
            b_pending <= 1'b0;
        end
    end

    wire        wr_commit = !rst && !b_pending && (aw_got || aw_fire) && (w_got || w_fire);
    wire [31:0] wr_addr   = aw_fire ? awaddr : awaddr_q;
    wire [31:0] wr_data   = w_fire  ? wdata  : wdata_q;
    wire _unused_wr = &{1'b0, wr_addr[31:3]};
    wire [7:0]  wr_byte   = wr_data[{wr_addr[1:0], 3'b0} +: 8];

    always @(posedge clk) begin
        if (rst) begin
            lcr <= 8'b0;
            scr <= 8'b0;
            dll <= 8'b0;
            dlm <= 8'b0;
        end else if (wr_commit) begin
            case (wr_addr[2:0])
                3'd0: begin
                    if (lcr[7]) dll <= wr_byte;
                    else begin
                        `ifndef SYNTHESIS
                        uart_putc({24'b0, wr_byte});
                        `endif
                    end
                end
                3'd1: if (lcr[7]) dlm <= wr_byte;
                3'd3: lcr <= wr_byte;
                3'd7: scr <= wr_byte;
                default: ;
            endcase
        end
    end
endmodule
