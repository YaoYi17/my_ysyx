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
    reg        r_mcause_intr;
    reg [3:0]  r_mcause_code;
    reg        r_mstatus_mprv;
    reg [1:0]  r_mstatus_mpp;
    reg        r_mstatus_mpie;
    reg        r_mstatus_mie;
    reg [47:0] mcycle;

    assign csr_mtvec   = {r_mtvec, 2'b00};
    assign csr_mepc    = {r_mepc,  2'b00};
    assign csr_mcause  = {r_mcause_intr, 27'b0, r_mcause_code};
    assign csr_mstatus = {14'b0, r_mstatus_mprv, 4'b0, r_mstatus_mpp, 3'b0, r_mstatus_mpie, 3'b0, r_mstatus_mie, 3'b0};
    assign csr_mcycle  = {16'b0, mcycle};

    // CSR 读
    assign csr_rdata =  (csr_raddr == `ysyx_25110285_CSR_IDX_MCYCLE)    ? mcycle[31:0]         :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MCYCLEH)   ? {16'b0, mcycle[47:32]} :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MVENDORID) ? 32'h79737978         :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MARCHID)   ? 32'd25110285         :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MTVEC)     ? csr_mtvec            :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MEPC)      ? csr_mepc             :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MCAUSE)    ? csr_mcause           :
                        (csr_raddr == `ysyx_25110285_CSR_IDX_MSTATUS)   ? csr_mstatus          :
                        32'b0;

    wire csr_wr_normal = !rst && inst_valid && !exc_taken && !mret_taken && csr_write_en;

    always @(posedge clk) begin
        if (csr_wr_normal && (csr_waddr == `ysyx_25110285_CSR_IDX_MTVEC)) begin
            r_mtvec <= alu_res[31:2];
        end
    end

    always @(posedge clk) begin
        if ((!rst && inst_valid && exc_taken) ||
            (csr_wr_normal && (csr_waddr == `ysyx_25110285_CSR_IDX_MEPC))) begin
            r_mepc <= exc_taken ? pc[31:2] : alu_res[31:2];
        end
    end

    // CSR 写
    always @(posedge clk) begin
        if (rst) begin
            r_mcause_intr  <= 1'b0;
            r_mcause_code  <= 4'b0;
            r_mstatus_mprv <= 1'b0;
            r_mstatus_mpp  <= 2'b11; // 复位值 0x1800
            r_mstatus_mpie <= 1'b0;
            r_mstatus_mie  <= 1'b0;
            mcycle         <= 48'b0;
        end else begin
            mcycle <= mcycle + 48'd1;

            if (inst_valid) begin
                if (exc_taken) begin
                    r_mcause_intr  <= 1'b0;
                    r_mcause_code  <= exc_cause;
                    r_mstatus_mpp  <= 2'b11;
                    r_mstatus_mpie <= r_mstatus_mie;
                    r_mstatus_mie  <= 1'b0;
                end else if (mret_taken) begin
                    r_mstatus_mpp  <= 2'b00;
                    r_mstatus_mpie <= 1'b1;
                    r_mstatus_mie  <= r_mstatus_mpie;
                end else if (csr_write_en) begin
                    case (csr_waddr)
                        `ysyx_25110285_CSR_IDX_MCAUSE: begin
                            r_mcause_intr <= alu_res[31];
                            r_mcause_code <= alu_res[3:0];
                        end
                        `ysyx_25110285_CSR_IDX_MSTATUS: begin
                            r_mstatus_mprv <= alu_res[17];
                            r_mstatus_mpp  <= alu_res[12:11];
                            r_mstatus_mpie <= alu_res[7];
                            r_mstatus_mie  <= alu_res[3];
                        end
                        default: ;
                    endcase
                end
            end
        end
    end

    wire _unused_ok = &{1'b0, pc[1:0]};

endmodule
