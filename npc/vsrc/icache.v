`include "dpi.vh"

module icache #(
    parameter OFFSET_WIDTH = 2,
    parameter INDEX_WIDTH  = 4
)(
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
    input         mem_arready,

    input [31:0] mem_rdata,
    input [1:0]  mem_rresp,
    input        mem_rvalid,
    output       mem_rready
);

    localparam S_IDLE   = 2'b00;
    localparam S_MEM_AR = 2'b01;
    localparam S_MEM_R  = 2'b10;
    localparam S_RESP   = 2'b11;

    localparam TAG_WIDTH  = 32 - INDEX_WIDTH - OFFSET_WIDTH;
    localparam BLOCK_NUM  = 1 << INDEX_WIDTH;
    localparam BLOCK_BITS = (1 << OFFSET_WIDTH) * 8;

    // 状态机与控制/暂存寄存器
    reg [1:0]  state;
    reg        bypass_q;
    reg [31:0] req_addr_q;
    reg [31:0] resp_data_q;
    reg [1:0]  resp_rresp_q;

    // Cache 存储阵列
    reg [BLOCK_BITS - 1 : 0] inst_arr [BLOCK_NUM - 1 : 0];
    reg [TAG_WIDTH  - 1 : 0] tag_arr  [BLOCK_NUM - 1 : 0];
    reg [BLOCK_NUM  - 1 : 0] valid_arr;

    // 地址切分
    wire [INDEX_WIDTH - 1 : 0] ar_idx  = ifu_araddr[OFFSET_WIDTH + INDEX_WIDTH - 1 : OFFSET_WIDTH];
    wire [TAG_WIDTH   - 1 : 0] ar_tag  = ifu_araddr[31 : OFFSET_WIDTH + INDEX_WIDTH];
    wire [INDEX_WIDTH - 1 : 0] req_idx = req_addr_q[OFFSET_WIDTH + INDEX_WIDTH - 1 : OFFSET_WIDTH];
    wire [TAG_WIDTH   - 1 : 0] req_tag = req_addr_q[31 : OFFSET_WIDTH + INDEX_WIDTH];

    // 可缓存区域与命中判断
    wire [3:0] ar_region = ifu_araddr[31:28];
    wire ar_cacheable = (ar_region == 4'h3) || // Flash
                        (ar_region == 4'h8) || (ar_region == 4'h9) || // PSRAM / riscv32e-npc 主存
                        (ar_region == 4'ha) || (ar_region == 4'hb);   // SDRAM

    wire ar_hit = ar_cacheable && valid_arr[ar_idx] && (tag_arr[ar_idx] == ar_tag);

    // 对外 AXI 通道输出
    assign ifu_arready = (!rst) && (state == S_IDLE);
    assign ifu_rvalid  = (!rst) && (state == S_RESP);
    assign ifu_rresp   = resp_rresp_q;
    assign ifu_rdata   = resp_data_q;

    assign mem_arsize  = 3'b010;
    assign mem_araddr  = req_addr_q;
    assign mem_arvalid = (!rst) && (state == S_MEM_AR);
    assign mem_rready  = (!rst) && (state == S_MEM_R);

    always @(posedge clk) begin
        if (rst) begin
            state        <= S_IDLE;
            valid_arr    <= {BLOCK_NUM{1'b0}};
            bypass_q     <= 1'b0;
            req_addr_q   <= 32'b0;
            resp_data_q  <= 32'b0;
            resp_rresp_q <= 2'b0;
        end else begin
            case (state)
                S_IDLE: begin
                    if (ifu_arready && ifu_arvalid) begin
                        if (ar_hit) begin
                            state        <= S_RESP;
                            resp_data_q  <= inst_arr[ar_idx];
                            resp_rresp_q <= 2'b00;
                        end else begin
                            state      <= S_MEM_AR;
                            req_addr_q <= ifu_araddr;
                            bypass_q   <= !ar_cacheable;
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
                        if (!bypass_q && (mem_rresp == 2'b00)) begin
                            valid_arr[req_idx] <= 1'b1;
                            tag_arr[req_idx]   <= req_tag;
                            inst_arr[req_idx]  <= mem_rdata;
                        end
                        state        <= S_RESP;
                        resp_data_q  <= mem_rdata;
                        resp_rresp_q <= mem_rresp;
                    end
                end
                S_RESP: begin
                    if(ifu_rvalid && ifu_rready) begin
                        state <= S_IDLE;
                    end
                end
                default: state <= S_IDLE;
            endcase
        end
    end

    `ifndef SYNTHESIS
    always @(posedge clk) begin
        if (!rst) begin
            perf_icache_tick(
                {30'b0, state},
                ifu_arvalid && ifu_arready,
                ifu_rvalid  && ifu_rready,
                ar_cacheable,
                ar_hit
            );
        end
    end
    `endif

endmodule
