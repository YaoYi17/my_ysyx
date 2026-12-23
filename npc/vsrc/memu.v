`include "defines.v"

module memu(
    input         clk,
    input         rst,

    input         in_valid,
    output        in_ready,
    output        out_valid,
    input         out_ready,
    input         flush,
    output        mem_valid,

    // ---- 来自 EXU ----
    input  [31:0] in_pc,
    input  [31:0] in_inst,
    input         in_ifu_fault,
    input  [31:0] in_alu_res,
    input  [31:0] in_rs2_data,
    input  [3:0]  in_rd_addr,
    input         in_pc_src,

    input         in_reg_write_en,
    input  [1:0]  in_wb_src,
    input         in_mem_write_en,
    input         in_mem_read_en,
    input  [2:0]  in_mem_type,

    input  [11:0] in_csr_addr,
    input         in_csr_write_en,
    input  [31:0] in_csr_rdata,

    input         in_ebreak_taken,
    input         in_ecall_taken,
    input         in_mret_taken,
    input         in_fence_i_taken,

    // ---- 发往后端 / WBU ----
    output reg [31:0] mem_pc,
    output reg [31:0] mem_inst,
    output reg        mem_ifu_fault,
    output reg [31:0] mem_alu_res,
    output reg [3:0]  mem_rd_addr,
    output reg        mem_pc_src,

    output reg        mem_reg_write_en,
    output reg [1:0]  mem_wb_src,
    output     [31:0] mem_rdata,
    output            mem_load_fault,
    output            mem_store_fault,

    output reg [11:0] mem_csr_addr,
    output reg        mem_csr_write_en,
    output reg [31:0] mem_csr_rdata,

    output reg        mem_ebreak_taken,
    output reg        mem_ecall_taken,
    output reg        mem_mret_taken,
    output reg        mem_fence_i_taken,

    // ---- LSU AXI4 接口 ----
    output [31:0] araddr,
    output        arvalid,
    input         arready,
    input  [31:0] rdata,
    input  [1:0]  rresp,
    input         rvalid,
    output        rready,
    output [31:0] awaddr,
    output        awvalid,
    input         awready,
    output [31:0] wdata,
    output [3:0]  wstrb,
    output        wvalid,
    input         wready,
    input  [1:0]  bresp,
    input         bvalid,
    output        bready,
    output [2:0]  arsize,
    output [2:0]  awsize
);

    reg        mem_valid_r;
    reg [31:0] mem_rs2_data_r;
    reg        mem_we_r;
    reg        mem_re_r;
    reg [2:0]  mem_type_r;

    wire lsu_done;
    wire ready_go = lsu_done;

    assign mem_valid = mem_valid_r;
    assign in_ready  = !rst && (!mem_valid_r || (ready_go && out_ready));
    assign out_valid = mem_valid_r && ready_go;
    wire   pipe_en   = in_valid && in_ready;

    always @(posedge clk) begin
        if(rst || flush) begin
            mem_valid_r <= 1'b0;
        end else if (in_ready) begin
            mem_valid_r <= in_valid;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            mem_pc            <= 32'b0;
            mem_inst          <= 32'h0000_0013;
            mem_ifu_fault     <= 1'b0;
            mem_alu_res       <= 32'b0;
            mem_rs2_data_r    <= 32'b0;
            mem_rd_addr       <= 4'b0;
            mem_pc_src        <= 1'b0;

            mem_reg_write_en  <= 1'b0;
            mem_wb_src        <= `WB_ALU;
            mem_we_r          <= 1'b0;
            mem_re_r          <= 1'b0;
            mem_type_r        <= 3'b0;

            mem_csr_addr      <= 12'b0;
            mem_csr_write_en  <= 1'b0;
            mem_csr_rdata     <= 32'b0;

            mem_ebreak_taken  <= 1'b0;
            mem_ecall_taken   <= 1'b0;
            mem_mret_taken    <= 1'b0;
            mem_fence_i_taken <= 1'b0;
        end else if (pipe_en) begin
            mem_pc            <= in_pc;
            mem_inst          <= in_inst;
            mem_ifu_fault     <= in_ifu_fault;
            mem_alu_res       <= in_alu_res;
            mem_rs2_data_r    <= in_rs2_data;
            mem_rd_addr       <= in_rd_addr;
            mem_pc_src        <= in_pc_src;

            mem_reg_write_en  <= in_reg_write_en;
            mem_wb_src        <= in_wb_src;
            mem_we_r          <= in_mem_write_en;
            mem_re_r          <= in_mem_read_en;
            mem_type_r        <= in_mem_type;

            mem_csr_addr      <= in_csr_addr;
            mem_csr_write_en  <= in_csr_write_en;
            mem_csr_rdata     <= in_csr_rdata;

            mem_ebreak_taken  <= in_ebreak_taken;
            mem_ecall_taken   <= in_ecall_taken;
            mem_mret_taken    <= in_mret_taken;
            mem_fence_i_taken <= in_fence_i_taken;
        end
    end

    lsu u_lsu(
        .clk         (clk),
        .rst         (rst),
        .addr        (mem_alu_res),
        .wdata_in    (mem_rs2_data_r),
        .mem_type    (mem_type_r),
        .mem_we      (mem_we_r),
        .mem_re      (mem_re_r),
        .exec_valid  (mem_valid_r),
        .lsu_done    (lsu_done),
        .mem_rdata   (mem_rdata),
        .araddr      (araddr),
        .arvalid     (arvalid),
        .arready     (arready),
        .rdata       (rdata),
        .rresp       (rresp),
        .rvalid      (rvalid),
        .rready      (rready),
        .awaddr      (awaddr),
        .awvalid     (awvalid),
        .awready     (awready),
        .wdata       (wdata),
        .wstrb       (wstrb),
        .wvalid      (wvalid),
        .wready      (wready),
        .bresp       (bresp),
        .bvalid      (bvalid),
        .bready      (bready),
        .arsize      (arsize),
        .awsize      (awsize),
        .load_fault  (mem_load_fault),
        .store_fault (mem_store_fault)
    );

endmodule
