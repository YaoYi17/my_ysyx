`include "defines.v"
`include "dpi.vh"

module ysyx_25110285_icache #(
    parameter OFFSET_WIDTH = `ysyx_25110285_ICACHE_OFFSET_WIDTH, // 2: 4B(1 word), 3: 8B(2 words), 4: 16B(4 words)
    parameter INDEX_WIDTH  = `ysyx_25110285_ICACHE_INDEX_WIDTH
)(

    input fence_i_flush,

    input clk,
    input rst,

    // 上游接口 (面对 IFU，icache 是 Slave)
    input [31:0] ifu_araddr,
    input        ifu_arvalid,
    output       ifu_arready,

    output [31:0] ifu_rdata,
    output [1:0]  ifu_rresp,
    output        ifu_rvalid,
    input         ifu_rready,

    // 下游接口 (面对 axi_arbiter，icache 是 Master)
    output [31:0] mem_araddr,
    output        mem_arvalid,
    output [2:0]  mem_arsize,
    output [7:0]  mem_arlen,
    output [1:0]  mem_arburst,
    input         mem_arready,

    input [31:0] mem_rdata,
    input [1:0]  mem_rresp,
    input        mem_rvalid,
    input        mem_rlast,
    output       mem_rready
);

    localparam S_IDLE   = 2'b00;
    localparam S_MEM_AR = 2'b01;
    localparam S_MEM_R  = 2'b10;
    localparam S_RESP   = 2'b11;

    localparam TAG_WIDTH       = 32 - INDEX_WIDTH - OFFSET_WIDTH;
    localparam BLOCK_NUM       = 1 << INDEX_WIDTH;
    localparam BLOCK_BITS      = (1 << OFFSET_WIDTH) * 8;
    localparam WORDS_PER_BLOCK = 1 << (OFFSET_WIDTH - 2);
    localparam WORD_OFF_W      = (OFFSET_WIDTH > 2) ? (OFFSET_WIDTH - 2) : 1;
    localparam [7:0] BURST_LEN = WORDS_PER_BLOCK - 1;
    localparam [WORD_OFF_W - 1:0] BEAT_ONE = 1;

    // 状态机与控制/暂存寄存器
    reg [1:0]              state;
    reg                    bypass_q;
    reg                    flush_inflight_q;
    reg [31:0]             req_addr_q;
    reg [1:0]              resp_rresp_q;
    reg [1:0]              burst_rresp_q;
    reg [WORD_OFF_W - 1:0] beat_cnt;

    // Cache 存储阵列
    reg [BLOCK_BITS - 1 : 0] inst_arr [BLOCK_NUM - 1 : 0];
    reg [TAG_WIDTH  - 1 : 0] tag_arr  [BLOCK_NUM - 1 : 0];
    reg [BLOCK_NUM  - 1 : 0] valid_arr;

    // 地址切分
    wire [INDEX_WIDTH - 1 : 0] ar_idx  = ifu_araddr[OFFSET_WIDTH + INDEX_WIDTH - 1 : OFFSET_WIDTH];
    wire [TAG_WIDTH   - 1 : 0] ar_tag  = ifu_araddr[31 : OFFSET_WIDTH + INDEX_WIDTH];
    wire [INDEX_WIDTH - 1 : 0] req_idx = req_addr_q[OFFSET_WIDTH + INDEX_WIDTH - 1 : OFFSET_WIDTH];
    wire [TAG_WIDTH   - 1 : 0] req_tag = req_addr_q[31 : OFFSET_WIDTH + INDEX_WIDTH];

    wire [WORD_OFF_W - 1 : 0] req_word_off;
    wire [31:0]               block_base_addr;
    wire [31:0]               cache_rdata;

    wire cache_fill_we = !rst && (state == S_MEM_R) && mem_rvalid && mem_rready && !bypass_q;

    generate
        if (OFFSET_WIDTH > 2) begin : gen_multi_word
            assign req_word_off    = req_addr_q[OFFSET_WIDTH - 1 : 2];
            assign block_base_addr = {req_addr_q[31 : OFFSET_WIDTH], {OFFSET_WIDTH{1'b0}}};
            assign cache_rdata     = inst_arr[req_idx][{req_word_off, 5'b0} +: 32];

            always @(posedge clk) begin
                if (cache_fill_we) begin
                    inst_arr[req_idx][{beat_cnt, 5'b0} +: 32] <= mem_rdata;
                end
            end
        end else begin : gen_single_word
            assign req_word_off    = 1'b0;
            assign block_base_addr = req_addr_q;
            assign cache_rdata     = inst_arr[req_idx];

            always @(posedge clk) begin
                if (cache_fill_we) begin
                    inst_arr[req_idx] <= mem_rdata;
                end
            end
        end
    endgenerate

    // 可缓存区域与命中判断
    wire [3:0] ar_region = ifu_araddr[31:28];
    wire ar_cacheable = (ar_region == 4'h3) || // Flash
                        (ar_region == 4'h8) || (ar_region == 4'h9) || // PSRAM / riscv32e-npc 主存
                        (ar_region == 4'ha) || (ar_region == 4'hb);   // SDRAM

    wire ar_hit = ar_cacheable && valid_arr[ar_idx] && (tag_arr[ar_idx] == ar_tag);

    wire [1:0] cur_rresp    = (burst_rresp_q != 2'b00) ? burst_rresp_q : mem_rresp;
    wire       bypass_r_pass = (state == S_MEM_R) && bypass_q;

    // 对外 AXI 通道输出
    assign ifu_arready = (!rst) && (state == S_IDLE);
    assign ifu_rvalid  = (!rst) && ((state == S_RESP) || (bypass_r_pass && mem_rvalid));
    assign ifu_rresp   = bypass_r_pass ? mem_rresp : resp_rresp_q;
    assign ifu_rdata   = bypass_r_pass ? mem_rdata : cache_rdata;

    assign mem_arsize  = 3'b010;
    assign mem_araddr  = bypass_q ? req_addr_q : block_base_addr;
    assign mem_arlen   = bypass_q ? 8'd0 : BURST_LEN;
    assign mem_arburst = 2'b01; // INCR
    assign mem_arvalid = (!rst) && (state == S_MEM_AR);
    assign mem_rready  = (!rst) && (state == S_MEM_R) && (bypass_q ? ifu_rready : 1'b1);

    always @(posedge clk) begin
        if (ifu_arready && ifu_arvalid) begin
            req_addr_q <= ifu_araddr;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            state            <= S_IDLE;
            valid_arr        <= {BLOCK_NUM{1'b0}};
            bypass_q         <= 1'b0;
            flush_inflight_q <= 1'b0;
            resp_rresp_q     <= 2'b0;
            burst_rresp_q    <= 2'b0;
            beat_cnt         <= {WORD_OFF_W{1'b0}};
        end else begin
            case (state)
                S_IDLE: begin
                    if (ifu_arready && ifu_arvalid) begin
                        if (ar_hit) begin
                            state        <= S_RESP;
                            resp_rresp_q <= 2'b00;
                        end else begin
                            state         <= S_MEM_AR;
                            bypass_q      <= !ar_cacheable;
                            burst_rresp_q <= 2'b00;
                            beat_cnt      <= {WORD_OFF_W{1'b0}};
                        end
                    end
                end
                S_MEM_AR: begin
                    if (mem_arvalid && mem_arready) begin
                        state <= S_MEM_R;
                    end
                end
                S_MEM_R: begin
                    if (mem_rvalid && mem_rready) begin
                        if (bypass_q) begin
                            state            <= S_IDLE;
                            flush_inflight_q <= 1'b0;
                        end else begin
                            burst_rresp_q <= cur_rresp;

                            if (mem_rlast) begin
                                if ((cur_rresp == 2'b00) && !flush_inflight_q) begin
                                    valid_arr[req_idx] <= 1'b1;
                                    tag_arr[req_idx]   <= req_tag;
                                end else begin
                                    valid_arr[req_idx] <= 1'b0;
                                end
                                flush_inflight_q <= 1'b0;
                                resp_rresp_q     <= cur_rresp;
                                state            <= S_RESP;
                            end else begin
                                beat_cnt <= beat_cnt + BEAT_ONE;
                            end
                        end
                    end
                end
                S_RESP: begin
                    if (ifu_rvalid && ifu_rready) begin
                        state <= S_IDLE;
                    end
                end
                default: state <= S_IDLE;
            endcase
            if (fence_i_flush) begin
                valid_arr <= {BLOCK_NUM{1'b0}};
                if ((state == S_MEM_AR) ||
                    ((state == S_MEM_R) && !(mem_rvalid && mem_rready && (bypass_q || mem_rlast)))) begin
                    flush_inflight_q <= 1'b1;
                end
            end
        end
    end

    `ifdef NPC_DPI
    always @(posedge clk) begin
        if (!rst) begin
            `ifdef NPC_PERF
            perf_icache_tick(
                {30'b0, state},
                ifu_arvalid && ifu_arready,
                ifu_rvalid  && ifu_rready,
                ar_cacheable,
                ar_hit,
                ifu_araddr,
                OFFSET_WIDTH,
                INDEX_WIDTH
            );
            `endif
        end
    end
    `endif

    wire _unused_ok = &{1'b0, req_word_off};

endmodule
