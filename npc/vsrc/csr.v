`include "defines.v"

module ysyx_25110285_csr(
    input clk,
    input rst,
    input [3:0]  csr_raddr,
    input [3:0]  csr_waddr,
    input        csr_write_en,
    input        exc_taken,
    input [3:0]  exc_cause,
    input        mret_taken,
    input [31:0] pc, 
    input [31:0] alu_res,

    input inst_valid,

    output [31:0] csr_rdata,
    output [31:0] csr_mtvec,
    output [31:0] csr_mepc,
    output [31:0] csr_mcause,
    output [31:0] csr_mstatus,
    output [63:0] csr_mcycle
);

    reg [29:0] r_mtvec, r_mepc;
    reg [31:0] r_mcause, r_mstatus;
    reg [63:0] mcycle; // 64位计数器

    assign csr_mtvec   = {r_mtvec, 2'b00};
    assign csr_mepc    = {r_mepc,  2'b00};
    assign csr_mcause  = r_mcause;
    assign csr_mstatus = r_mstatus;
    assign csr_mcycle  = mcycle;

    // CSR 读
    assign csr_rdata =  (csr_raddr == `ysyx_25110285_CSR_IDX_MCYCLE)    ? mcycle[31:0]  :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MCYCLEH)   ? mcycle[63:32] :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MVENDORID) ? 32'h79737978  :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MARCHID)   ? 32'd25110285  :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MTVEC)     ? csr_mtvec     :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MEPC)      ? csr_mepc      :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MCAUSE)    ? r_mcause      :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MSTATUS)   ? r_mstatus     :
                        32'b0;

    // CSR 写
    always @(posedge clk) begin
        if (rst) begin
            r_mtvec   <= 30'b0;
            r_mcause  <= 32'b0;
            r_mepc    <= 30'b0;
            r_mstatus <= 32'h1800;
            mcycle    <= 64'b0;
        end else begin
            // mcycle 计数器自增
            mcycle <= mcycle + 64'd1;

            if (inst_valid) begin
                if (exc_taken) begin
                    r_mcause  <= {28'b0, exc_cause};
                    r_mepc    <= pc[31:2];
                    r_mstatus <= {r_mstatus[31:13], 2'b11, r_mstatus[10:8], r_mstatus[3], r_mstatus[6:4], 1'b0, r_mstatus[2:0]};
                end else if (mret_taken) begin
                    r_mstatus <= {r_mstatus[31:13], 2'b00, r_mstatus[10:8], 1'b1, r_mstatus[6:4], r_mstatus[7], r_mstatus[2:0]};
                end else if (csr_write_en) begin
                    case (csr_waddr)
                        `ysyx_25110285_CSR_IDX_MCYCLE:  mcycle[31:0]  <= alu_res;
                        `ysyx_25110285_CSR_IDX_MCYCLEH: mcycle[63:32] <= alu_res;
                        `ysyx_25110285_CSR_IDX_MTVEC:   r_mtvec       <= alu_res[31:2];
                        `ysyx_25110285_CSR_IDX_MEPC:    r_mepc        <= alu_res[31:2];
                        `ysyx_25110285_CSR_IDX_MCAUSE:  r_mcause      <= alu_res;
                        `ysyx_25110285_CSR_IDX_MSTATUS: r_mstatus     <= alu_res;
                        default: ; 
                    endcase
                end
            end
        end
    end

    wire _unused_ok = &{1'b0, pc[1:0]};

endmodule
