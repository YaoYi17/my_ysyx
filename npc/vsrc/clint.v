module ysyx_25110285_clint (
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
    wire _unused_ok = &{1'b0, araddr[31:3], araddr[1:0], awaddr, wdata, wstrb};

    reg [63:0] mtime;
    always @(posedge clk) begin
        if (rst) mtime <= 64'b0;
        else     mtime <= mtime + 64'd1;
    end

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
                rdata     <= araddr[2] ? mtime[63:32] : mtime[31:0];
            end
        end else if (rready) begin
            r_pending <= 1'b0;
        end
    end

    // ---- 写通道（只读寄存器：空握手防误写死锁，不修改 mtime） ----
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
    assign bresp   = 2'b00;

endmodule
