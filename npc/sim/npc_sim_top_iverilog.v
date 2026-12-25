`timescale 1ns/1ns

module npc_sim_top_iverilog;
    localparam [31:0] BOOT_BASE = 32'h3000_0000;
    localparam [31:0] MEM_BASE  = 32'h8000_0000;
    localparam [31:0] MEM_SIZE  = 32'h0800_0000; // 128 MB，与 AM trm.c 一致
    localparam [31:0] UART_ADDR = 32'h1000_0000;
    localparam [31:0] RTC_LOW   = 32'ha000_0048;
    localparam [31:0] RTC_HIGH  = 32'ha000_004c;
    localparam integer MAX_STALL = 100000;

    reg clock = 1'b0;
    reg reset = 1'b1;
    always #5 clock = ~clock;

    // ---- 行为级内存（字节数组，默认全为 X，匹配 objcopy -O verilog） ----
    reg [7:0] pmem [0:MEM_SIZE-1];

    reg [8*256-1:0] hex_path;
    reg dump_vcd = 1'b0;
    integer max_cyc = 0;

    initial begin
        if (!$value$plusargs("HEX=%s", hex_path)) begin
            $display("Usage: vvp sim.vvp +HEX=/path/to/prog.hex [+VCD=1] [+MAX_CYC=N]");
            $finish;
        end
        $display("[iverilog] Loading hex: %0s", hex_path);
        $readmemh(hex_path, pmem);

        if ($test$plusargs("VCD")) begin
            dump_vcd = 1'b1;
            $dumpfile("wave.vcd");
            // 只 dump CPU 内部，避免把 128MB pmem 写爆磁盘
            $dumpvars(0, u_cpu);
        end
        void'($value$plusargs("MAX_CYC=%d", max_cyc));

        repeat (10) @(posedge clock);
        @(negedge clock) reset = 1'b0;
    end

    // ---- AXI4 连线 ----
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

    reg [63:0] cycle_cnt = 64'd0;
    reg [63:0] inst_cnt  = 64'd0;
    integer    stall_cnt = 0;

    function automatic is_valid_raddr(input [31:0] addr);
        reg [31:0] aligned;
        begin
            aligned = addr & 32'hffff_fffc;
            is_valid_raddr = (aligned == RTC_LOW) || (aligned == RTC_HIGH) ||
                             ((aligned & 32'hffff_fff0) == BOOT_BASE) ||
                             (aligned >= MEM_BASE && aligned < MEM_BASE + MEM_SIZE);
        end
    endfunction

    function automatic [31:0] pmem_read_word(input [31:0] addr);
        reg [31:0] aligned;
        reg [31:0] off;
        begin
            aligned = addr & 32'hffff_fffc;
            if (aligned == RTC_LOW) begin
                pmem_read_word = cycle_cnt[31:0];
            end else if (aligned == RTC_HIGH) begin
                pmem_read_word = cycle_cnt[63:32];
            end else if (aligned == BOOT_BASE) begin
                pmem_read_word = 32'h8000_02b7; // lui  t0, 0x80000
            end else if (aligned == BOOT_BASE + 32'd4) begin
                pmem_read_word = 32'h0002_8067; // jalr x0, t0, 0
            end else if ((aligned & 32'hffff_fff0) == BOOT_BASE) begin
                pmem_read_word = 32'h0000_0013; // nop（补齐 icache 16B burst）
            end else if (aligned >= MEM_BASE && aligned < MEM_BASE + MEM_SIZE) begin
                off = aligned - MEM_BASE;
                pmem_read_word = {pmem[off + 3], pmem[off + 2], pmem[off + 1], pmem[off]};
            end else begin
                pmem_read_word = 32'h0;
            end
        end
    endfunction

    // ---- AXI4 读通道（支持 INCR burst 与 SLVERR） ----
    reg        r_busy;
    reg [31:0] r_next_addr, r_data_q;
    reg [1:0]  r_resp_q;
    reg [7:0]  r_len_q, r_beat_q;
    reg [3:0]  r_id_q;

    assign arready = !reset && !r_busy;
    assign rvalid  = !reset &&  r_busy;
    assign rdata   = r_data_q;
    assign rresp   = r_resp_q;
    assign rid     = r_id_q;
    assign rlast   = (r_beat_q == r_len_q);

    wire [31:0] ar_aligned = araddr & 32'hffff_fffc;

    always @(posedge clock) begin
        if (reset) begin
            r_busy      <= 1'b0;
            r_next_addr <= 32'b0;
            r_data_q    <= 32'b0;
            r_resp_q    <= 2'b00;
            r_len_q     <= 8'b0;
            r_beat_q    <= 8'b0;
            r_id_q      <= 4'b0;
        end else if (!r_busy) begin
            if (arvalid && arready) begin
                r_busy      <= 1'b1;
                r_data_q    <= pmem_read_word(ar_aligned);
                r_resp_q    <= is_valid_raddr(ar_aligned) ? 2'b00 : 2'b10;
                r_next_addr <= ar_aligned + 32'd4;
                r_len_q     <= arlen;
                r_beat_q    <= 8'd0;
                r_id_q      <= arid;
            end
        end else if (rvalid && rready) begin
            if (rlast) begin
                r_busy <= 1'b0;
            end else begin
                r_data_q    <= pmem_read_word(r_next_addr);
                r_resp_q    <= is_valid_raddr(r_next_addr) ? 2'b00 : 2'b10;
                r_next_addr <= r_next_addr + 32'd4;
                r_beat_q    <= r_beat_q + 8'd1;
            end
        end
    end

    // ---- AXI4 写通道（支持 AW/W 同拍或先后到达、UART 与 SLVERR） ----
    reg        w_resp_busy, aw_seen, w_seen;
    reg [31:0] aw_addr_q, w_data_q;
    reg [3:0]  aw_id_q, w_strb_q;
    reg [1:0]  b_resp_q;

    assign awready = !reset && !w_resp_busy && !aw_seen;
    assign wready  = !reset && !w_resp_busy && !w_seen;
    assign bvalid  = !reset &&  w_resp_busy;
    assign bresp   = b_resp_q;
    assign bid     = aw_id_q;

    wire        aw_now    = aw_seen || (awvalid && awready);
    wire        w_now     = w_seen  || (wvalid  && wready);
    wire [31:0] eff_waddr = aw_seen ? aw_addr_q : awaddr;
    wire [31:0] eff_wdata = w_seen  ? w_data_q  : wdata;
    wire [3:0]  eff_wstrb = w_seen  ? w_strb_q  : wstrb;
    wire [3:0]  eff_wid   = aw_seen ? aw_id_q   : awid;
    wire [31:0] w_base    = eff_waddr & 32'hffff_fffc;
    wire [31:0] w_off     = w_base - MEM_BASE;

    always @(posedge clock) begin
        if (reset) begin
            w_resp_busy <= 1'b0;
            aw_seen     <= 1'b0;
            w_seen      <= 1'b0;
            aw_addr_q   <= 32'b0;
            w_data_q    <= 32'b0;
            aw_id_q     <= 4'b0;
            w_strb_q    <= 4'b0;
            b_resp_q    <= 2'b00;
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
                if (w_base == UART_ADDR) begin
                    if (eff_wstrb[0]) begin
                        $write("%c", eff_wdata[7:0]);
                        $fflush();
                    end
                    b_resp_q <= 2'b00;
                end else if (w_base >= MEM_BASE && w_base < MEM_BASE + MEM_SIZE) begin
                    if (eff_wstrb[0]) pmem[w_off + 0] <= eff_wdata[7:0];
                    if (eff_wstrb[1]) pmem[w_off + 1] <= eff_wdata[15:8];
                    if (eff_wstrb[2]) pmem[w_off + 2] <= eff_wdata[23:16];
                    if (eff_wstrb[3]) pmem[w_off + 3] <= eff_wdata[31:24];
                    b_resp_q <= 2'b00;
                end else begin
                    $display("[iverilog] Write SLVERR at 0x%08x", eff_waddr);
                    b_resp_q <= 2'b10;
                end
                aw_id_q     <= eff_wid;
                aw_seen     <= 1'b0;
                w_seen      <= 1'b0;
                w_resp_busy <= 1'b1;
            end
        end else if (bvalid && bready) begin
            w_resp_busy <= 1'b0;
        end
    end

    // ---- X 态监控、EBREAK 结束、死锁超时 ----
    always @(posedge clock) begin
        if (!reset) begin
            cycle_cnt <= cycle_cnt + 64'd1;

            if ((arvalid === 1'bx) || (awvalid === 1'bx) || (wvalid === 1'bx) ||
                (rready  === 1'bx) || (bready  === 1'bx) ||
                (arvalid === 1'b1 && ^araddr === 1'bx) ||
                (awvalid === 1'b1 && ^awaddr === 1'bx) ||
                (wvalid  === 1'b1 && ^wstrb  === 1'bx) ||
                (u_cpu.wb_valid === 1'bx)) begin
                $display("\n[X-PROP] cyc=%0d pc=0x%08x arvalid=%b araddr=0x%08x awvalid=%b awaddr=0x%08x wvalid=%b wstrb=%b wb_valid=%b",
                         cycle_cnt, u_cpu.wb_pc, arvalid, araddr, awvalid, awaddr, wvalid, wstrb, u_cpu.wb_valid);
                $fatal(1);
            end

            if (u_cpu.wb_valid === 1'b1) begin
                stall_cnt <= 0;
                inst_cnt  <= inst_cnt + 64'd1;

                if (^u_cpu.wb_inst === 1'bx) begin
                    $display("\n[X-INST] cyc=%0d pc=0x%08x inst=0x%08x", cycle_cnt, u_cpu.wb_pc, u_cpu.wb_inst);
                    $fatal(1);
                end

                if (u_cpu.wb_ebreak_taken === 1'b1) begin
                    $display("\n[iverilog] Hit EBREAK at PC = 0x%08x, a0 = 0x%08x",
                             u_cpu.wb_pc, u_cpu.ysyx_25110285_rf.rf[10]);
                    $display("Cycles: %0d, Instructions: %0d", cycle_cnt, inst_cnt + 64'd1);
                    if (u_cpu.ysyx_25110285_rf.rf[10] === 32'd0) begin
                        $display("HIT GOOD TRAP");
                        $finish;
                    end else begin
                        $display("HIT BAD TRAP");
                        $fatal(1);
                    end
                end
            end else begin
                stall_cnt <= stall_cnt + 1;
                if (stall_cnt >= MAX_STALL) begin
                    $display("\n[DEADLOCK] no commit for %0d cycles, pc=0x%08x", MAX_STALL, u_cpu.wb_pc);
                    $fatal(1);
                end
            end

            if (max_cyc > 0 && cycle_cnt >= max_cyc) begin
                $display("\n[TIMEOUT] reached MAX_CYC=%0d, pc=0x%08x", max_cyc, u_cpu.wb_pc);
                $fatal(1);
            end
        end
    end
endmodule
