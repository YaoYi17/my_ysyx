`include "dpi.vh"

module ysyx_25110285_axi_arbiter #(
    parameter ROUND_ROBIN = 1   //1:轮询，0:优先级
)(
    input clk,
    input rst,

//MASTER 0 
    input  [31:0] m0_araddr,
    input         m0_arvalid,
    output        m0_arready,

    output [31:0] m0_radata,
    output [1:0]  m0_rresp,
    output        m0_rvalid,
    output        m0_rlast,
    input         m0_rready,

    input  [31:0] m0_awaddr,
    input         m0_awvalid,
    output        m0_awready,

    input  [31:0] m0_wdata,
    input  [3:0]  m0_wstrb,
    input         m0_wvalid,
    output        m0_wready,

    output [1:0]  m0_bresp,
    output        m0_bvalid,
    input         m0_bready,

//MASTER 1
    input  [31:0] m1_araddr,
    input         m1_arvalid,
    output        m1_arready,

    output [31:0] m1_radata,
    output [1:0]  m1_rresp,
    output        m1_rvalid,
    output        m1_rlast,
    input         m1_rready,

    input  [31:0] m1_awaddr,
    input         m1_awvalid,
    output        m1_awready,

    input  [31:0] m1_wdata,
    input  [3:0]  m1_wstrb,
    input         m1_wvalid,
    output        m1_wready,

    output [1:0]  m1_bresp,
    output        m1_bvalid,
    input         m1_bready,

//SLAVE
    output [31:0] s_araddr,
    output        s_arvalid,
    input         s_arready,

    input  [31:0] s_rdata,
    input  [1:0]  s_rresp,
    input         s_rvalid,
    input         s_rlast,
    output        s_rready,

    output [31:0] s_awaddr,
    output        s_awvalid,
    input         s_awready,

    output [31:0] s_wdata,
    output [3:0]  s_wstrb,
    output        s_wvalid,
    input         s_wready,

    input  [1:0]  s_bresp,
    input         s_bvalid,
    output        s_bready,

    output [2:0]  s_arsize,
    output [7:0]  s_arlen,
    output [1:0]  s_arburst,
    output [2:0]  s_awsize,
    input  [2:0]  m0_arsize,
    input  [7:0]  m0_arlen,
    input  [1:0]  m0_arburst,
    input  [2:0]  m0_awsize,
    input  [2:0]  m1_arsize,
    input  [7:0]  m1_arlen,
    input  [1:0]  m1_arburst,
    input  [2:0]  m1_awsize
);

    localparam ARB_IDLE = 2'b00;
    localparam ARB_M0   = 2'b01;
    localparam ARB_M1   = 2'b10;

    reg [1:0] arb_state;
    reg       lock_write; //0:读锁定，1:写锁定
    reg       last_grant; //0:上次m0，1:上次m1

    wire m0_rd_req = m0_arvalid;
    wire m0_wr_req = m0_awvalid || m0_wvalid;
    wire m0_req    = m0_rd_req  || m0_wr_req;

    wire m1_rd_req = m1_arvalid;
    wire m1_wr_req = m1_awvalid || m1_wvalid;
    wire m1_req    = m1_rd_req  || m1_wr_req;

    //m0,m1同时请求时的裁决：固定优先级选m1,轮询选 !last_grant
    wire grant_m1_on_tie = (ROUND_ROBIN == 0) ? 1'b1 : !last_grant;
    wire choose_m1 = m1_req && (!m0_req || grant_m1_on_tie);

    wire r_done = s_rvalid && s_rready && s_rlast;
    wire b_done = s_bvalid && s_bready;

    always @(posedge clk) begin
        if (rst) begin
            arb_state <= ARB_IDLE;
            lock_write <= 1'b0;
            last_grant <= 1'b0;
        end else begin
            case (arb_state)
                ARB_IDLE: begin
                    if (choose_m1) begin
                        arb_state <= ARB_M1;
                        last_grant <= 1'b1;
                        lock_write <= m1_wr_req;
                    end else if (m0_req) begin
                            arb_state <= ARB_M0;
                            last_grant <= 1'b0;
                            lock_write <= m0_wr_req;
                        end
                    end
                ARB_M0,ARB_M1:begin
                    if ((!lock_write && r_done) || (lock_write && b_done)) begin
                        arb_state <= ARB_IDLE;
                    end
                end
                default: arb_state <= ARB_IDLE;
            endcase
        end
    end

    wire sel_m0_rd = !rst && (arb_state == ARB_M0) && !lock_write;
    wire sel_m0_wr = !rst && (arb_state == ARB_M0) && lock_write;

    wire sel_m1_rd = !rst && (arb_state == ARB_M1) && !lock_write;
    wire sel_m1_wr = !rst && (arb_state == ARB_M1) && lock_write;

//ar M->S
    assign s_araddr  = sel_m1_rd ? m1_araddr : m0_araddr;
    assign s_arvalid = sel_m0_rd ? m0_arvalid :
                       sel_m1_rd ? m1_arvalid : 1'b0;
    assign m0_arready = sel_m0_rd ? s_arready : 1'b0;
    assign m1_arready = sel_m1_rd ? s_arready : 1'b0;

    assign s_arsize  = sel_m1_rd ? m1_arsize  : m0_arsize;
    assign s_arlen   = sel_m1_rd ? m1_arlen   : m0_arlen;
    assign s_arburst = sel_m1_rd ? m1_arburst : m0_arburst;

//r S->M
    assign m0_radata = s_rdata;
    assign m0_rresp  = s_rresp;
    assign m0_rvalid = sel_m0_rd ? s_rvalid : 1'b0;
    assign m0_rlast  = s_rlast;

    assign m1_radata = s_rdata;
    assign m1_rresp  = s_rresp;
    assign m1_rvalid = sel_m1_rd ? s_rvalid : 1'b0;
    assign m1_rlast  = s_rlast;

    assign s_rready  = sel_m0_rd ? m0_rready :
                       sel_m1_rd ? m1_rready : 1'b0;

//aw M->S
    assign s_awaddr  = sel_m1_wr ? m1_awaddr : m0_awaddr;
    assign s_awvalid = sel_m0_wr ? m0_awvalid :
                       sel_m1_wr ? m1_awvalid : 1'b0;
    assign m0_awready = sel_m0_wr ? s_awready : 1'b0;
    assign m1_awready = sel_m1_wr ? s_awready : 1'b0;

    assign s_awsize  = sel_m1_wr ? m1_awsize : m0_awsize;

//w M->S
    assign s_wdata   = sel_m1_wr ? m1_wdata : m0_wdata;
    assign s_wstrb   = sel_m1_wr ? m1_wstrb : m0_wstrb;
    assign s_wvalid  = sel_m0_wr ? m0_wvalid :
                       sel_m1_wr ? m1_wvalid : 1'b0;
    assign m0_wready = sel_m0_wr ? s_wready : 1'b0;
    assign m1_wready = sel_m1_wr ? s_wready : 1'b0;

//b S->M
    assign m0_bresp  = s_bresp;
    assign m0_bvalid = sel_m0_wr ? s_bvalid : 1'b0;

    assign m1_bresp  = s_bresp;
    assign m1_bvalid = sel_m1_wr ? s_bvalid : 1'b0;

    assign s_bready  = sel_m0_wr ? m0_bready :
                       sel_m1_wr ? m1_bready : 1'b0;

    `ifdef NPC_DPI
    always @(posedge clk) begin
        if (!rst) begin
            assert(!m0_awvalid && !m0_wvalid && !m0_bready);
            `ifdef NPC_PERF
            perf_arb_tick(
                {30'b0, arb_state},
                m0_req,
                m1_req,
                choose_m1
            );
            `endif
        end
    end
    `endif

endmodule
