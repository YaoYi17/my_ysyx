module npc_sim_top (
    input clock,
    input reset
);
    import "DPI-C" function int  npc_pmem_read(input int raddr);
    import "DPI-C" function void npc_pmem_write(input int waddr, input int wdata, input byte wmask);

    // Master AXI4 wires
    wire        awready, awvalid, wready, wvalid, wlast, bready, bvalid;
    wire        arready, arvalid, rready, rvalid, rlast;
    wire [31:0] awaddr, wdata, araddr, rdata;
    wire [3:0]  awid, wstrb, bid, arid, rid;
    wire [7:0]  awlen, arlen;
    wire [2:0]  awsize, arsize;
    wire [1:0]  awburst, bresp, arburst, rresp;

    ysyx_25110285 u_cpu (
        .clock             (clock),
        .reset             (reset),
        .io_interrupt      (1'b0),

        .io_master_awready (awready),
        .io_master_awvalid (awvalid),
        .io_master_awaddr  (awaddr),
        .io_master_awid    (awid),
        .io_master_awlen   (awlen),
        .io_master_awsize  (awsize),
        .io_master_awburst (awburst),
        .io_master_wready  (wready),
        .io_master_wvalid  (wvalid),
        .io_master_wdata   (wdata),
        .io_master_wstrb   (wstrb),
        .io_master_wlast   (wlast),
        .io_master_bready  (bready),
        .io_master_bvalid  (bvalid),
        .io_master_bresp   (bresp),
        .io_master_bid     (bid),
        .io_master_arready (arready),
        .io_master_arvalid (arvalid),
        .io_master_araddr  (araddr),
        .io_master_arid    (arid),
        .io_master_arlen   (arlen),
        .io_master_arsize  (arsize),
        .io_master_arburst (arburst),
        .io_master_rready  (rready),
        .io_master_rvalid  (rvalid),
        .io_master_rresp   (rresp),
        .io_master_rdata   (rdata),
        .io_master_rlast   (rlast),
        .io_master_rid     (rid),

        .io_slave_awready  (),
        .io_slave_awvalid  (1'b0),
        .io_slave_awaddr   (32'b0),
        .io_slave_awid     (4'b0),
        .io_slave_awlen    (8'b0),
        .io_slave_awsize   (3'b0),
        .io_slave_awburst  (2'b0),
        .io_slave_wready   (),
        .io_slave_wvalid   (1'b0),
        .io_slave_wdata    (32'b0),
        .io_slave_wstrb    (4'b0),
        .io_slave_wlast    (1'b0),
        .io_slave_bready   (1'b0),
        .io_slave_bvalid   (),
        .io_slave_bresp    (),
        .io_slave_bid      (),
        .io_slave_arready  (),
        .io_slave_arvalid  (1'b0),
        .io_slave_araddr   (32'b0),
        .io_slave_arid     (4'b0),
        .io_slave_arlen    (8'b0),
        .io_slave_arsize   (3'b0),
        .io_slave_arburst  (2'b0),
        .io_slave_rready   (1'b0),
        .io_slave_rvalid   (),
        .io_slave_rresp    (),
        .io_slave_rdata    (),
        .io_slave_rlast    (),
        .io_slave_rid      ()
    );

    // ---- 轻量 AXI4 读通道（1 拍响应，原生支持 INCR 突发） ----
    reg        r_busy;
    reg [31:0] r_next_addr;
    reg [31:0] r_data_q;
    reg [7:0]  r_len_q, r_beat_q;
    reg [3:0]  r_id_q;

    assign arready = !reset && !r_busy;
    assign rvalid  = !reset &&  r_busy;
    assign rdata   = r_data_q;
    assign rresp   = 2'b00;
    assign rid     = r_id_q;
    assign rlast   = (r_beat_q == r_len_q);

    always @(posedge clock) begin
        if (reset) begin
            r_busy      <= 1'b0;
            r_next_addr <= 32'b0;
            r_data_q    <= 32'b0;
            r_len_q     <= 8'b0;
            r_beat_q    <= 8'b0;
            r_id_q      <= 4'b0;
        end else if (!r_busy) begin
            if (arvalid && arready) begin
                r_busy      <= 1'b1;
                r_data_q    <= npc_pmem_read(araddr & 32'hffff_fffc);
                r_next_addr <= (araddr & 32'hffff_fffc) + 32'd4;
                r_len_q     <= arlen;
                r_beat_q    <= 8'd0;
                r_id_q      <= arid;
            end
        end else if (rvalid && rready) begin
            if (rlast) begin
                r_busy <= 1'b0;
            end else begin
                r_data_q    <= npc_pmem_read(r_next_addr);
                r_next_addr <= r_next_addr + 32'd4;
                r_beat_q    <= r_beat_q + 8'd1;
            end
        end
    end

    // ---- 轻量 AXI4 写通道（兼容 AW/W 同拍或先后到达） ----
    reg        w_resp_busy, aw_seen, w_seen;
    reg [31:0] aw_addr_q, w_data_q;
    reg [3:0]  aw_id_q, w_strb_q;

    assign awready = !reset && !w_resp_busy && !aw_seen;
    assign wready  = !reset && !w_resp_busy && !w_seen;
    assign bvalid  = !reset &&  w_resp_busy;
    assign bresp   = 2'b00;
    assign bid     = aw_id_q;

    wire aw_now = aw_seen || (awvalid && awready);
    wire w_now  = w_seen  || (wvalid  && wready);
    wire [31:0] eff_waddr = aw_seen ? aw_addr_q : awaddr;
    wire [31:0] eff_wdata = w_seen  ? w_data_q  : wdata;
    wire [3:0]  eff_wstrb = w_seen  ? w_strb_q  : wstrb;
    wire [3:0]  eff_wid   = aw_seen ? aw_id_q   : awid;

    always @(posedge clock) begin
        if (reset) begin
            w_resp_busy <= 1'b0;
            aw_seen     <= 1'b0;
            w_seen      <= 1'b0;
            aw_addr_q   <= 32'b0;
            w_data_q    <= 32'b0;
            aw_id_q     <= 4'b0;
            w_strb_q    <= 4'b0;
        end else if (!w_resp_busy) begin
            if (awvalid && awready) begin
                aw_addr_q <= awaddr;
                aw_id_q   <= awid;
                aw_seen   <= 1'b1;
            end
            if (wvalid && wready) begin
                w_data_q <= wdata;
                w_strb_q <= wstrb;
                w_seen   <= 1'b1;
            end
            if (aw_now && w_now) begin
                npc_pmem_write(eff_waddr, eff_wdata, {4'b0, eff_wstrb});
                aw_id_q     <= eff_wid;
                aw_seen     <= 1'b0;
                w_seen      <= 1'b0;
                w_resp_busy <= 1'b1;
            end
        end else if (bvalid && bready) begin
            w_resp_busy <= 1'b0;
        end
    end

    wire _unused_ok = &{1'b0, awlen, awsize, awburst, wlast, arsize, arburst};
endmodule