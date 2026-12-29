`include "defines.v"
`include "dpi.vh"

module ysyx_25110285_lsu(
    input         clk,
    input         rst,

    // ---- 标准流水握手 ----
    input         in_valid,
    output        in_ready,
    output        out_valid,    // ls_valid_r && lsu_done（可传往 WBU）
    input         out_ready,
    input         flush,
    output        ls_valid,    // ls_valid_r（给 ID 冒险检测用）

    // ---- 来自 EXU ----
    input  [31:0] in_pc,
    input  [31:0] in_pc_plus4,
    input  [31:0] in_inst,
    input         in_ifu_fault,
    input  [31:0] in_alu_res,
    input  [31:0] in_rs2_data,
    input  [3:0]  in_rd_addr,
    input         in_pc_src,

    input         in_reg_write_en,
    input  [1:0]  in_wb_src,
    input         in_ls_write_en,
    input         in_ls_read_en,
    input  [2:0]  in_ls_type,

    input  [3:0]  in_csr_addr,
    input         in_csr_write_en,
    input  [31:0] in_csr_rdata,

    input         in_ebreak_taken,
    input         in_ecall_taken,
    input         in_mret_taken,
    input         in_fence_i_taken,

    // ---- 发往 WBU ----
    output reg [31:0] ls_pc,
    output reg [31:0] ls_inst,
    output reg        ls_ifu_fault,
    output reg [31:0] ls_alu_res,
    output reg [3:0]  ls_rd_addr,
    output reg        ls_pc_src,

    output reg        ls_reg_write_en,
    output reg [1:0]  ls_wb_src,
    output reg [31:0] ls_rdata,
    output            ls_load_fault,
    output            ls_store_fault,
    output            ls_is_mmio,

    output reg [3:0]  ls_csr_addr,
    output reg        ls_csr_write_en,
    output     [31:0] ls_csr_rdata,

    output reg        ls_ebreak_taken,
    output reg        ls_ecall_taken,
    output reg        ls_mret_taken,
    output reg        ls_fence_i_taken,

    // ---- AXI4 接口 ----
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

    output reg [31:0] wdata,
    output reg [3:0]  wstrb,
    output        wvalid,
    input         wready,

    input  [1:0]  bresp,
    input         bvalid,
    output        bready,

    output [2:0]  arsize,
    output [2:0]  awsize
);

    // EX/LS 流水级寄存器
    reg        ls_valid_r;
    reg [31:0] ls_extra_data_r;
    reg        ls_we_r;
    reg        ls_re_r;
    reg [2:0]  ls_type_r;

    wire lsu_done;
    wire ready_go = lsu_done;

    assign ls_valid = ls_valid_r;
    assign in_ready  = !rst && (!ls_valid_r || (ready_go && out_ready));
    assign out_valid = ls_valid_r && ready_go;
    wire   pipe_en   = in_valid && in_ready;

    always @(posedge clk) begin
        if (rst || flush) begin
            ls_valid_r <= 1'b0;
        end else if (in_ready) begin
            ls_valid_r <= in_valid;
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            ls_ifu_fault     <= 1'b0;
            ls_pc_src        <= 1'b0;

            ls_reg_write_en  <= 1'b0;
            ls_wb_src        <= `ysyx_25110285_WB_ALU;
            ls_we_r          <= 1'b0;
            ls_re_r          <= 1'b0;

            ls_csr_write_en  <= 1'b0;

            ls_ebreak_taken  <= 1'b0;
            ls_ecall_taken   <= 1'b0;
            ls_mret_taken    <= 1'b0;
            ls_fence_i_taken <= 1'b0;
        end else if (pipe_en) begin
            ls_ifu_fault     <= in_ifu_fault;
            ls_pc_src        <= in_pc_src;

            ls_reg_write_en  <= in_reg_write_en;
            ls_wb_src        <= in_wb_src;
            ls_we_r          <= in_ls_write_en;
            ls_re_r          <= in_ls_read_en;

            ls_csr_write_en  <= in_csr_write_en;

            ls_ebreak_taken  <= in_ebreak_taken;
            ls_ecall_taken   <= in_ecall_taken;
            ls_mret_taken    <= in_mret_taken;
            ls_fence_i_taken <= in_fence_i_taken;
        end
    end

    always @(posedge clk) begin
        if (pipe_en) begin
            ls_pc           <= in_pc;
            ls_inst         <= in_inst;
            ls_alu_res      <= in_alu_res;
            ls_extra_data_r <= (in_wb_src == `ysyx_25110285_WB_CSR) ? in_csr_rdata :
                               in_ls_write_en                      ? in_rs2_data  :
                                                                     in_pc_plus4;
            ls_rd_addr      <= in_rd_addr;
            ls_type_r       <= in_ls_type;
            ls_csr_addr     <= in_csr_addr;
        end
    end


    wire [31:0] addr     = ls_alu_res;
    wire [31:0] wdata_in = ls_extra_data_r;
    assign ls_csr_rdata  = ls_extra_data_r;
    wire [2:0] ls_type   = ls_type_r;
    wire ls_we           = ls_we_r;
    wire ls_re           = ls_re_r;
    wire exec_valid      = ls_valid_r;

`ifdef NPC_SIM
    wire ls_addr_is_normal_mem = (addr >= 32'h8000_0000) && (addr < 32'h8800_0000);
`else
    wire ls_addr_is_normal_mem =
        ((addr >= 32'h0f00_0000) && (addr < 32'h0f00_2000)) || // SRAM (8KB)
        ((addr >= 32'h2000_0000) && (addr < 32'h2000_1000)) || // MROM (4KB)
        ((addr >= 32'h3000_0000) && (addr < 32'h3100_0000)) || // FLASH (16MB)
        ((addr >= 32'h8000_0000) && (addr < 32'h8040_0000)) || // PSRAM (4MB)
        ((addr >= 32'ha000_0000) && (addr < 32'ha800_0000));   // SDRAM (128MB)
`endif
    wire ls_addr_is_mmio = !ls_addr_is_normal_mem;
    assign ls_is_mmio = (ls_re || ls_we) && ls_addr_is_mmio;


    wire [2:0] req_size = (ls_type == `ysyx_25110285_MEM_TYPE_BYTE || ls_type == `ysyx_25110285_MEM_TYPE_BYTE_U) ? 3'b000 :
                          (ls_type == `ysyx_25110285_MEM_TYPE_HALF || ls_type == `ysyx_25110285_MEM_TYPE_HALF_U) ? 3'b001 : 3'b010;

    assign arsize = req_size;
    assign awsize = req_size;

    wire [31:0] raw_rdata = rdata;

    reg [15:0] half_data;
    reg [7:0]  byte_data;
    always @(*) begin
        ls_rdata = raw_rdata;
        half_data = 16'b0;
        byte_data = 8'b0;

        case (ls_type)
            `ysyx_25110285_MEM_TYPE_WORD: ls_rdata = raw_rdata;

            `ysyx_25110285_MEM_TYPE_HALF, `ysyx_25110285_MEM_TYPE_HALF_U: begin
                half_data = addr[1] ? raw_rdata[31:16] : raw_rdata[15:0];
                ls_rdata = (ls_type == `ysyx_25110285_MEM_TYPE_HALF)
                          ? {{16{half_data[15]}}, half_data}
                          : {16'b0, half_data};
            end
            `ysyx_25110285_MEM_TYPE_BYTE, `ysyx_25110285_MEM_TYPE_BYTE_U: begin
                case (addr[1:0])
                    2'b00: byte_data = raw_rdata[7:0];
                    2'b01: byte_data = raw_rdata[15:8];
                    2'b10: byte_data = raw_rdata[23:16];
                    2'b11: byte_data = raw_rdata[31:24];
                    default: byte_data = 8'b0;
                endcase
                ls_rdata = (ls_type == `ysyx_25110285_MEM_TYPE_BYTE)
                          ? {{24{byte_data[7]}}, byte_data}
                          : {24'b0, byte_data};
            end

            default: ls_rdata = raw_rdata;
        endcase
    end

    always @(*) begin
        wstrb = 4'b0000;
        wdata = 32'd0;
        if (ls_we) begin
            case (ls_type)
                `ysyx_25110285_MEM_TYPE_WORD: begin
                    wstrb = 4'b1111;
                    wdata = wdata_in;
                end
                `ysyx_25110285_MEM_TYPE_HALF: begin
                    wstrb = (addr[1] ? 4'b1100 : 4'b0011);
                    wdata = {wdata_in[15:0], wdata_in[15:0]};
                end
                `ysyx_25110285_MEM_TYPE_BYTE: begin
                    wstrb = 4'b0001 << addr[1:0];
                    wdata = {4{wdata_in[7:0]}};
                end
                default: ;
            endcase
        end
    end

    localparam LSU_IDLE      = 3'd0;
    localparam LSU_READ_AR   = 3'd1;
    localparam LSU_READ_R    = 3'd2;
    localparam LSU_WRITE_REQ = 3'd3;
    localparam LSU_WRITE_B   = 3'd4;

    reg [2:0] lsu_state;
    reg aw_done;
    reg w_done;

    assign araddr  = addr;
    assign awaddr  = addr;

    assign arvalid = !rst && (lsu_state == LSU_READ_AR);
    assign rready  = !rst && (lsu_state == LSU_READ_R);
    assign awvalid = !rst && (lsu_state == LSU_WRITE_REQ) && !aw_done;
    assign wvalid  = !rst && (lsu_state == LSU_WRITE_REQ) && !w_done;
    assign bready  = !rst && (lsu_state == LSU_WRITE_B);

    wire aw_fire = awvalid && awready;
    wire w_fire  = wvalid && wready;
    wire b_fire  = bvalid && bready;
    wire r_fire  = rvalid && rready;
    wire ar_fire = arvalid && arready;

    assign ls_load_fault  = (lsu_state == LSU_READ_R)  && r_fire && (rresp != 2'b00);
    assign ls_store_fault = (lsu_state == LSU_WRITE_B) && b_fire && (bresp != 2'b00);

    assign lsu_done = (lsu_state == LSU_IDLE)    ? (exec_valid && !ls_re && !ls_we) :
                      (lsu_state == LSU_READ_R)  ? r_fire :
                      (lsu_state == LSU_WRITE_B) ? b_fire : 1'b0;

    always @(posedge clk) begin
        if (rst) begin
            lsu_state <= LSU_IDLE;
            aw_done   <= 1'b0;
            w_done    <= 1'b0;
        end else begin
            case (lsu_state)
                LSU_IDLE: begin
                    if (exec_valid) begin
                        if (ls_re) begin
                            lsu_state <= LSU_READ_AR;
                        end else if (ls_we) begin
                            aw_done   <= 1'b0;
                            w_done    <= 1'b0;
                            lsu_state <= LSU_WRITE_REQ;
                        end
                    end
                end
                LSU_READ_AR: begin
                    if (ar_fire) begin
                        lsu_state <= LSU_READ_R;
                    end
                end
                LSU_READ_R: begin
                    if (r_fire) begin
                        lsu_state <= LSU_IDLE;
                    end
                end
                LSU_WRITE_REQ: begin
                    if (aw_fire) begin
                        aw_done <= 1'b1;
                    end
                    if (w_fire) begin
                        w_done <= 1'b1;
                    end
                    if ((aw_done || aw_fire) && (w_done || w_fire)) begin
                        aw_done   <= 1'b0;
                        w_done    <= 1'b0;
                        lsu_state <= LSU_WRITE_B;
                    end
                end
                LSU_WRITE_B: begin
                    if (b_fire) begin
                        lsu_state <= LSU_IDLE;
                    end
                end
                default: lsu_state <= LSU_IDLE;
            endcase
        end
    end

`ifdef NPC_DPI
    always @(posedge clk) begin
        if (!rst) begin
            if (r_fire && (rresp != 2'b00))
                $display("\033[1;31m[Access Fault] LSU load error at addr = 0x%08x, rresp = %b\033[0m", addr, rresp);
            if (b_fire && (bresp != 2'b00))
                $display("\033[1;31m[Access Fault] LSU store error at addr = 0x%08x, bresp = %b\033[0m", addr, bresp);
            if ((ls_we || ls_re) && lsu_done) begin
                trace_mem(ls_we, addr, ls_we ? wdata : ls_rdata, {29'b0, ls_type});
            end
            `ifdef NPC_PERF
            perf_lsu_tick(
                {29'b0, lsu_state},
                exec_valid,
                ls_re,
                ls_we,
                r_fire,
                b_fire,
                addr
            );
            `endif
        end
    end
`endif

    wire _unused_ok = &{1'b0, rresp, bresp};

endmodule
