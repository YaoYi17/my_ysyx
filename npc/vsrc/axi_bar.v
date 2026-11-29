module axi_bar #(
    parameter [31:0] S0_BASE = 32'h8000_0000,
    parameter [31:0] S0_MASK = 32'hf800_0000, // 128MB SRAM  [0x8000_0000, 0x87ff_ffff]
    parameter [31:0] S1_BASE = 32'h1000_0000,
    parameter [31:0] S1_MASK = 32'hffff_f000, // 4KB   UART  [0x1000_0000, 0x1000_0fff]
    parameter [31:0] S2_BASE = 32'h0200_0000,
    parameter [31:0] S2_MASK = 32'hffff_0000  // 64KB  CLINT [0x0200_0000, 0x0200_ffff]
)(
    input         clk,
    input         rst,

    // ================= 上游入口 (接 u_arbiter 的 mem_*) =================
    input  [31:0] m_araddr,
    input         m_arvalid,
    output        m_arready,
    output [31:0] m_rdata,
    output [1:0]  m_rresp,
    output        m_rvalid,
    input         m_rready,
    input  [31:0] m_awaddr,
    input         m_awvalid,
    output        m_awready,
    input  [31:0] m_wdata,
    input  [3:0]  m_wstrb,
    input         m_wvalid,
    output        m_wready,
    output [1:0]  m_bresp,
    output        m_bvalid,
    input         m_bready,

    // ================= S0: SRAM =================
    output [31:0] s0_araddr,
    output        s0_arvalid,
    input         s0_arready,
    input  [31:0] s0_rdata,
    input  [1:0]  s0_rresp,
    input         s0_rvalid,
    output        s0_rready,
    output [31:0] s0_awaddr,
    output        s0_awvalid,
    input         s0_awready,
    output [31:0] s0_wdata,
    output [3:0]  s0_wstrb,
    output        s0_wvalid,
    input         s0_wready,
    input  [1:0]  s0_bresp,
    input         s0_bvalid,
    output        s0_bready,

    // ================= S1: UART =================
    output [31:0] s1_araddr,
    output        s1_arvalid,
    input         s1_arready,
    input  [31:0] s1_rdata,
    input  [1:0]  s1_rresp,
    input         s1_rvalid,
    output        s1_rready,
    output [31:0] s1_awaddr,
    output        s1_awvalid,
    input         s1_awready,
    output [31:0] s1_wdata,
    output [3:0]  s1_wstrb,
    output        s1_wvalid,
    input         s1_wready,
    input  [1:0]  s1_bresp,
    input         s1_bvalid,
    output        s1_bready,

    // ================= S2: CLINT =================
    output [31:0] s2_araddr,
    output        s2_arvalid,
    input         s2_arready,
    input  [31:0] s2_rdata,
    input  [1:0]  s2_rresp,
    input         s2_rvalid,
    output        s2_rready,
    output [31:0] s2_awaddr,
    output        s2_awvalid,
    input         s2_awready,
    output [31:0] s2_wdata,
    output [3:0]  s2_wstrb,
    output        s2_wvalid,
    input         s2_wready,
    input  [1:0]  s2_bresp,
    input         s2_bvalid,
    output        s2_bready,

    // ================= SE: Error Slave =================
    output [31:0] se_araddr,
    output        se_arvalid,
    input         se_arready,
    input  [31:0] se_rdata,
    input  [1:0]  se_rresp,
    input         se_rvalid,
    output        se_rready,
    output [31:0] se_awaddr,
    output        se_awvalid,
    input         se_awready,
    output [31:0] se_wdata,
    output [3:0]  se_wstrb,
    output        se_wvalid,
    input         se_wready,
    input  [1:0]  se_bresp,
    input         se_bvalid,
    output        se_bready
);

    localparam XBAR_IDLE = 1'b0;
    localparam XBAR_BUSY = 1'b1;

    localparam [1:0] SEL_S0  = 2'd0;
    localparam [1:0] SEL_S1  = 2'd1;
    localparam [1:0] SEL_S2  = 2'd2;
    localparam [1:0] SEL_ERR = 2'd3;

    reg       state;
    reg [1:0] target_q;
    reg       lock_write;

    // 写请求仅看 m_awvalid，确保译码时 m_awaddr 有效
    wire rd_req = m_arvalid;
    wire wr_req = m_awvalid;

    wire [31:0] req_addr = wr_req ? m_awaddr : m_araddr;
    wire        hit_s0   = ((req_addr & S0_MASK) == S0_BASE);
    // 同时兼容 0x1000_0000 与 AM 默认串口 0xa000_03f8
    wire        hit_s1   = ((req_addr & S1_MASK) == S1_BASE) ||
                           ((req_addr & 32'hffff_fff8) == 32'ha000_03f8);
    // 同时兼容 0x0200_0000 与 AM 默认时钟 0xa000_0048
    wire        hit_s2   = ((req_addr & S2_MASK) == S2_BASE) ||
                           ((req_addr & 32'hffff_fff8) == 32'ha000_0048);

    wire [1:0]  dec_sel  = hit_s0 ? SEL_S0 :
                           hit_s1 ? SEL_S1 :
                           hit_s2 ? SEL_S2 : SEL_ERR;

    wire r_done = m_rvalid && m_rready;
    wire b_done = m_bvalid && m_bready;

    always @(posedge clk) begin
        if (rst) begin
            state      <= XBAR_IDLE;
            target_q   <= SEL_S0;
            lock_write <= 1'b0;
        end else begin
            case (state)
                XBAR_IDLE: begin
                    if (wr_req || rd_req) begin
                        state      <= XBAR_BUSY;
                        target_q   <= dec_sel;
                        lock_write <= wr_req;
                    end
                end
                XBAR_BUSY: begin
                    if ((!lock_write && r_done) || (lock_write && b_done)) begin
                        state <= XBAR_IDLE;
                    end
                end
            endcase
        end
    end

    // 凡访问非 SRAM 区域（UART / CLINT 等 MMIO），统一通知 C++ 跳过本条指令的 DiffTest
    `ifndef SYNTHESIS
    import "DPI-C" function void difftest_skip_mmio();
    always @(posedge clk) begin
        if (!rst && (state == XBAR_IDLE) && (wr_req || rd_req) && (dec_sel != SEL_S0)) begin
            difftest_skip_mmio();
        end
    end
    `endif

    wire sel_s0_rd = !rst && (state == XBAR_BUSY) && !lock_write && (target_q == SEL_S0);
    wire sel_s1_rd = !rst && (state == XBAR_BUSY) && !lock_write && (target_q == SEL_S1);
    wire sel_s2_rd = !rst && (state == XBAR_BUSY) && !lock_write && (target_q == SEL_S2);
    wire sel_se_rd = !rst && (state == XBAR_BUSY) && !lock_write && (target_q == SEL_ERR);

    wire sel_s0_wr = !rst && (state == XBAR_BUSY) &&  lock_write && (target_q == SEL_S0);
    wire sel_s1_wr = !rst && (state == XBAR_BUSY) &&  lock_write && (target_q == SEL_S1);
    wire sel_s2_wr = !rst && (state == XBAR_BUSY) &&  lock_write && (target_q == SEL_S2);
    wire sel_se_wr = !rst && (state == XBAR_BUSY) &&  lock_write && (target_q == SEL_ERR);

    // ---- 1. AR 通道 ----
    assign s0_araddr = m_araddr; assign s1_araddr = m_araddr;
    assign s2_araddr = m_araddr; assign se_araddr = m_araddr;

    assign s0_arvalid = sel_s0_rd ? m_arvalid : 1'b0;
    assign s1_arvalid = sel_s1_rd ? m_arvalid : 1'b0;
    assign s2_arvalid = sel_s2_rd ? m_arvalid : 1'b0;
    assign se_arvalid = sel_se_rd ? m_arvalid : 1'b0;

    assign m_arready  = sel_s0_rd ? s0_arready :
                        sel_s1_rd ? s1_arready :
                        sel_s2_rd ? s2_arready :
                        sel_se_rd ? se_arready : 1'b0;

    // ---- 2. R 通道 ----
    assign m_rdata    = (target_q == SEL_S0) ? s0_rdata :
                        (target_q == SEL_S1) ? s1_rdata :
                        (target_q == SEL_S2) ? s2_rdata : se_rdata;
    assign m_rresp    = (target_q == SEL_S0) ? s0_rresp :
                        (target_q == SEL_S1) ? s1_rresp :
                        (target_q == SEL_S2) ? s2_rresp : se_rresp;
    assign m_rvalid   = sel_s0_rd ? s0_rvalid :
                        sel_s1_rd ? s1_rvalid :
                        sel_s2_rd ? s2_rvalid :
                        sel_se_rd ? se_rvalid : 1'b0;

    assign s0_rready  = sel_s0_rd ? m_rready : 1'b0;
    assign s1_rready  = sel_s1_rd ? m_rready : 1'b0;
    assign s2_rready  = sel_s2_rd ? m_rready : 1'b0;
    assign se_rready  = sel_se_rd ? m_rready : 1'b0;

    // ---- 3. AW 通道 ----
    assign s0_awaddr = m_awaddr; assign s1_awaddr = m_awaddr;
    assign s2_awaddr = m_awaddr; assign se_awaddr = m_awaddr;

    assign s0_awvalid = sel_s0_wr ? m_awvalid : 1'b0;
    assign s1_awvalid = sel_s1_wr ? m_awvalid : 1'b0;
    assign s2_awvalid = sel_s2_wr ? m_awvalid : 1'b0;
    assign se_awvalid = sel_se_wr ? m_awvalid : 1'b0;

    assign m_awready  = sel_s0_wr ? s0_awready :
                        sel_s1_wr ? s1_awready :
                        sel_s2_wr ? s2_awready :
                        sel_se_wr ? se_awready : 1'b0;

    // ---- 4. W 通道 ----
    assign s0_wdata = m_wdata; assign s0_wstrb = m_wstrb;
    assign s1_wdata = m_wdata; assign s1_wstrb = m_wstrb;
    assign s2_wdata = m_wdata; assign s2_wstrb = m_wstrb;
    assign se_wdata = m_wdata; assign se_wstrb = m_wstrb;

    assign s0_wvalid = sel_s0_wr ? m_wvalid : 1'b0;
    assign s1_wvalid = sel_s1_wr ? m_wvalid : 1'b0;
    assign s2_wvalid = sel_s2_wr ? m_wvalid : 1'b0;
    assign se_wvalid = sel_se_wr ? m_wvalid : 1'b0;

    assign m_wready  = sel_s0_wr ? s0_wready :
                       sel_s1_wr ? s1_wready :
                       sel_s2_wr ? s2_wready :
                       sel_se_wr ? se_wready : 1'b0;

    // ---- 5. B 通道 ----
    assign m_bresp   = (target_q == SEL_S0) ? s0_bresp :
                       (target_q == SEL_S1) ? s1_bresp :
                       (target_q == SEL_S2) ? s2_bresp : se_bresp;
    assign m_bvalid  = sel_s0_wr ? s0_bvalid :
                       sel_s1_wr ? s1_bvalid :
                       sel_s2_wr ? s2_bvalid :
                       sel_se_wr ? se_bvalid : 1'b0;

    assign s0_bready = sel_s0_wr ? m_bready : 1'b0;
    assign s1_bready = sel_s1_wr ? m_bready : 1'b0;
    assign s2_bready = sel_s2_wr ? m_bready : 1'b0;
    assign se_bready = sel_se_wr ? m_bready : 1'b0;

endmodule
