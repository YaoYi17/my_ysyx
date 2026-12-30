module ysyx_25110285_axi_bar #(
    parameter [31:0] CLINT_BASE = 32'h0200_0000,
    parameter [31:0] CLINT_MASK = 32'hffff_0000  // [0x0200_0000, 0x0200_ffff]
)(
    input         clk,
    input         rst,

    // ================= 上游入口 (接 u_axi_arbiter) =================
    input  [31:0] m_araddr,
    input  [2:0]  m_arsize,
    input  [7:0]  m_arlen,
    input  [1:0]  m_arburst,
    input         m_arvalid,
    output        m_arready,
    output [31:0] m_rdata,
    output [1:0]  m_rresp,
    output        m_rvalid,
    output        m_rlast,
    input         m_rready,
    input  [31:0] m_awaddr,
    input  [2:0]  m_awsize,
    input         m_awvalid,
    output        m_awready,
    input  [31:0] m_wdata,
    input  [3:0]  m_wstrb,
    input         m_wvalid,
    output        m_wready,
    output [1:0]  m_bresp,
    output        m_bvalid,
    input         m_bready,

    // ================= S0: 外部 SoC (接 io_master_*) =================
    output [31:0] s0_araddr,
    output [2:0]  s0_arsize,
    output [7:0]  s0_arlen,
    output [1:0]  s0_arburst,
    output        s0_arvalid,
    input         s0_arready,
    input  [31:0] s0_rdata,
    input  [1:0]  s0_rresp,
    input         s0_rvalid,
    input         s0_rlast,
    output        s0_rready,
    output [31:0] s0_awaddr,
    output [2:0]  s0_awsize,
    output        s0_awvalid,
    input         s0_awready,
    output [31:0] s0_wdata,
    output [3:0]  s0_wstrb,
    output        s0_wvalid,
    input         s0_wready,
    input  [1:0]  s0_bresp,
    input         s0_bvalid,
    output        s0_bready,

    // ================= S1: 核内 CLINT =================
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
    output        s1_bready
);

    localparam XBAR_IDLE = 1'b0;
    localparam XBAR_BUSY = 1'b1;

    localparam SEL_SOC   = 1'b0;
    localparam SEL_CLINT = 1'b1;

    reg       state;
    reg       target_q;
    reg       lock_write;

    // 写请求仅看 m_awvalid，确保译码时 m_awaddr 有效
    wire rd_req = m_arvalid;
    wire wr_req = m_awvalid;

    wire [31:0] req_addr = wr_req ? m_awaddr : m_araddr;
    wire        hit_clint   = ((req_addr & CLINT_MASK) == CLINT_BASE);
    wire        dec_sel  = hit_clint ? SEL_CLINT : SEL_SOC;

    wire r_done = m_rvalid && m_rready && m_rlast;
    wire b_done = m_bvalid && m_bready;

    always @(posedge clk) begin
        if (rst) begin
            state      <= XBAR_IDLE;
            target_q   <= SEL_SOC;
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
/*
    // 凡访问非 SRAM 区域（UART / CLINT 等 MMIO），统一通知 C++ 跳过本条指令的 DiffTest
    `ifndef SYNTHESIS
    import "DPI-C" function void difftest_skip_mmio();
    `ifdef NPC_SIM
    wire is_mmio = hit_clint || (req_addr < 32'h8000_0000) || (req_addr >= 32'h8800_0000);
    `else
    wire is_mmio = hit_clint || ((req_addr & 32'hffff_fffc) == 32'h1000_0000) ||
                                ((req_addr & 32'hff00_0000) == 32'h2100_0000);
    `endif
    always @(posedge clk) begin
        if (!rst && (state == XBAR_IDLE) && (wr_req || rd_req) && is_mmio) begin
            difftest_skip_mmio();
        end
    end
    `endif
*/
    wire sel_s0_rd = !rst && (state == XBAR_BUSY) && !lock_write && (target_q == SEL_SOC);
    wire sel_s1_rd = !rst && (state == XBAR_BUSY) && !lock_write && (target_q == SEL_CLINT);

    wire sel_s0_wr = !rst && (state == XBAR_BUSY) &&  lock_write && (target_q == SEL_SOC);
    wire sel_s1_wr = !rst && (state == XBAR_BUSY) &&  lock_write && (target_q == SEL_CLINT);

    // 1. AR
    assign s0_araddr  = m_araddr;
    assign s0_arsize  = m_arsize;
    assign s0_arlen   = m_arlen;
    assign s0_arburst = m_arburst;
    assign s1_araddr  = m_araddr;
    assign s0_arvalid = sel_s0_rd ? m_arvalid : 1'b0;
    assign s1_arvalid = sel_s1_rd ? m_arvalid : 1'b0;
    assign m_arready  = sel_s0_rd ? s0_arready :
                        sel_s1_rd ? s1_arready : 1'b0;

    // 2. R
    assign m_rdata    = (target_q == SEL_CLINT) ? s1_rdata : s0_rdata;
    assign m_rresp    = (target_q == SEL_CLINT) ? s1_rresp : s0_rresp;
    assign m_rlast    = (target_q == SEL_CLINT) ? 1'b1     : s0_rlast;
    assign m_rvalid   = sel_s0_rd ? s0_rvalid :
                        sel_s1_rd ? s1_rvalid : 1'b0;
    assign s0_rready  = sel_s0_rd ? m_rready : 1'b0;
    assign s1_rready  = sel_s1_rd ? m_rready : 1'b0;

    // 3. AW
    assign s0_awaddr  = m_awaddr;
    assign s0_awsize  = m_awsize;
    assign s1_awaddr  = m_awaddr;
    assign s0_awvalid = sel_s0_wr ? m_awvalid : 1'b0;
    assign s1_awvalid = sel_s1_wr ? m_awvalid : 1'b0;
    assign m_awready  = sel_s0_wr ? s0_awready :
                        sel_s1_wr ? s1_awready : 1'b0;

    // 4. W
    assign s0_wdata   = m_wdata;  assign s0_wstrb = m_wstrb;
    assign s1_wdata   = m_wdata;  assign s1_wstrb = m_wstrb;
    assign s0_wvalid  = sel_s0_wr ? m_wvalid : 1'b0;
    assign s1_wvalid  = sel_s1_wr ? m_wvalid : 1'b0;
    assign m_wready   = sel_s0_wr ? s0_wready :
                        sel_s1_wr ? s1_wready : 1'b0;

    // 5. B
    assign m_bresp    = (target_q == SEL_CLINT) ? s1_bresp : s0_bresp;
    assign m_bvalid   = sel_s0_wr ? s0_bvalid :
                        sel_s1_wr ? s1_bvalid : 1'b0;
    assign s0_bready  = sel_s0_wr ? m_bready : 1'b0;
    assign s1_bready  = sel_s1_wr ? m_bready : 1'b0;

endmodule
