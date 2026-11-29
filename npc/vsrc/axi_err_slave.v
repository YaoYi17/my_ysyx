module axi_err_slave (
    input         clk,
    input         rst,

    input  [31:0] araddr,
    input         arvalid,
    output        arready,
    output [31:0] rdata,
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
    localparam [1:0] RESP_DECERR = 2'b10;

    wire _unused_ok = &{1'b0, araddr, awaddr, wdata, wstrb};

    // ---- 读通道 ----
    reg r_pending;
    always @(posedge clk) begin
        if (rst) begin
            r_pending <= 1'b0;
        end else if (!r_pending && arvalid) begin
            r_pending <= 1'b1;
        end else if (r_pending && rready) begin
            r_pending <= 1'b0;
        end
    end

    assign arready = !rst && !r_pending;
    assign rvalid  = !rst &&  r_pending;
    assign rdata   = 32'h0000_0000;
    assign rresp   = RESP_DECERR;

    // ---- 写通道（兼容 AW/W 同拍或错拍到达） ----
    reg aw_got, w_got, b_pending;
    wire aw_fire = awvalid && awready;
    wire w_fire  = wvalid  && wready;

    always @(posedge clk) begin
        if (rst) begin
            aw_got    <= 1'b0;
            w_got     <= 1'b0;
            b_pending <= 1'b0;
        end else if (!b_pending) begin
            if ((aw_got || aw_fire) && (w_got || w_fire)) begin
                aw_got    <= 1'b0;
                w_got     <= 1'b0;
                b_pending <= 1'b1;
            end else begin
                if (aw_fire) aw_got <= 1'b1;
                if (w_fire)  w_got  <= 1'b1;
            end
        end else if (bready) begin
            b_pending <= 1'b0;
        end
    end

    assign awready = !rst && !b_pending && !aw_got;
    assign wready  = !rst && !b_pending && !w_got;
    assign bvalid  = !rst &&  b_pending;
    assign bresp   = RESP_DECERR;

endmodule
