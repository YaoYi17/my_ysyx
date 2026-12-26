`include "defines.v"

module ysyx_25110285_csr(
    input clk,
    input rst,
    input [11:0] csr_raddr,
    input [11:0] csr_waddr,
    input csr_write_en,
    input exc_taken,
    input[31:0] exc_cause,
    input mret_taken,
    input [31:0] pc, 
    input [31:0] alu_res,

    input inst_valid,

    output [31:0] csr_rdata,
    output [31:0] csr_mtvec,
    output [31:0] csr_mepc,
    output [31:0] csr_mcause,
    output [31:0] csr_mstatus

    //input  timer_irq,
    //input  [31:0] intr_epc,
    //output intr_taken
);

    //reg [31:0] r_mie;

    reg [31:0] r_mtvec, r_mepc, r_mcause, r_mstatus;
    reg [63:0] mcycle; // 64位计数器

    assign csr_mtvec = r_mtvec;
    assign csr_mepc = r_mepc;
    assign csr_mcause = r_mcause;
    assign csr_mstatus = r_mstatus;

    //assign intr_taken = inst_valid && timer_irq && r_mie[7] && r_mstatus[3] && !ecall_taken && !mret_taken && !csr_write_en;

    // CSR 读
    assign csr_rdata =  (csr_raddr == `ysyx_25110285_CSR_MCYCLE) ? mcycle[31:0] :
                        (csr_raddr == `ysyx_25110285_CSR_MCYCLEH)? mcycle[63:32] :
                        (csr_raddr == `ysyx_25110285_CSR_MVENDORID)? 32'h79737978 :
                        (csr_raddr == `ysyx_25110285_CSR_MARCHID)? 32'd25110285 :
                        (csr_raddr == `ysyx_25110285_CSR_MTVEC) ? r_mtvec :
                        (csr_raddr == `ysyx_25110285_CSR_MEPC)  ? r_mepc  :
                        (csr_raddr == `ysyx_25110285_CSR_MCAUSE)? r_mcause:
                        (csr_raddr == `ysyx_25110285_CSR_MSTATUS)? r_mstatus:
                        32'b0;

    // CSR 写
    always @(posedge clk) begin
        if (rst) begin
            r_mtvec <= 32'b0;
            r_mcause <= 32'b0;
            r_mepc <= 32'b0;
            r_mstatus <= 32'h1800;
            mcycle <= 64'b0;
            //r_mie <= 32'b0;
        end else begin
            // mcycle 计数器自增
            mcycle <= mcycle + 1;

            if (inst_valid) begin
                if (exc_taken) begin
                    r_mcause <= exc_cause; // ecall 异常号为 11
                    r_mepc <= pc;       // 保存异常发生时的 PC
                    r_mstatus <= {r_mstatus[31:13], 2'b11, r_mstatus[10:8], r_mstatus[3], r_mstatus[6:4], 1'b0, r_mstatus[2:0]}; // 更新 mstatus
                //end else if (intr_taken) begin
                //    r_mcause <= 32'h8000_0007;
                //    r_mepc   <= intr_epc;
                //    r_mstatus <= {r_mstatus[31:13], 2'b11, r_mstatus[10:8],r_mstatus[3], r_mstatus[6:4], 1'b0, r_mstatus[2:0]};
                end else if (mret_taken) begin
                    r_mstatus <= {r_mstatus[31:13], 2'b00, r_mstatus[10:8], 1'b1, r_mstatus[6:4], r_mstatus[7], r_mstatus[2:0]}; // 恢复 mstatus
                end else if (csr_write_en) begin
                    case (csr_waddr)
                        `ysyx_25110285_CSR_MCYCLE:  mcycle[31:0]  <= alu_res;
                        `ysyx_25110285_CSR_MCYCLEH: mcycle[63:32] <= alu_res;
                        `ysyx_25110285_CSR_MTVEC: r_mtvec <= alu_res;
                        `ysyx_25110285_CSR_MEPC:  r_mepc <= alu_res;
                        `ysyx_25110285_CSR_MCAUSE:r_mcause <= alu_res;
                        `ysyx_25110285_CSR_MSTATUS:r_mstatus <= alu_res;
                       // `ysyx_25110285_CSR_MIE: r_mie <= csr_wdata & 32'h0000_0888;
                        default: ; 
                    endcase
                end
            end
        end
    end

endmodule
