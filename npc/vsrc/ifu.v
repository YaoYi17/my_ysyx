`include "defines.v"
`include "dpi.vh"
//import "DPI-C" function int  pmem_read(input int raddr);

module ifu(

    input clk,
    input rst,
    input pc_src,
    input [31:0] jalr_target,
    input ecall_taken,
    input mret_taken,
    input [31:0] csr_mtvec,
    input [31:0] csr_mepc,

    output [31:0] pc,
    output [31:0] ifu_inst,
    output [31:0] next_pc,
    
    output ifu_valid,

    //请求通道 IFU -> IROM
    output [31:0] addr,
    output        addr_valid,
    input         addr_ready,

    //响应通道 IROM -> IFU
    input [31:0]  inst,
    input         inst_valid,
    output        inst_ready

);

    reg [31:0] pc_reg;
    assign pc = pc_reg;
    wire [31:0] pc_plus4;

    localparam IFU_IDLE = 1'b0;        
    localparam IFU_WAIT = 1'b1;

    reg state;

    assign addr = pc_reg;
    assign addr_valid = (state == IFU_IDLE);
    assign inst_ready = (state == IFU_WAIT);
    assign ifu_valid = (state == IFU_WAIT) && (inst_valid && inst_ready);

    //assign inst = resp_inst;
    //assign inst_valid = (state == IFU_WAIT) && resp_valid;

    assign ifu_inst = ifu_valid ? inst : 32'h0000_0013;

    always @(posedge clk) begin
        if (rst) begin
            pc_reg <= 32'h8000_0000;
            state <= IFU_IDLE;
        end else begin
            case (state)
                IFU_IDLE: begin
                    if (addr_valid && addr_ready) begin
                        state <= IFU_WAIT;
                    end
                end
                IFU_WAIT: begin
                    if (inst_valid && inst_ready) begin
                        pc_reg <= next_pc;
                        state <= IFU_IDLE;
                    end
                end
                default: begin
                    pc_reg <= 32'h8000_0000;
                    state <= IFU_IDLE;
                end
            endcase
        end
    end

    assign pc_plus4 = pc_reg + 4;

    // ---- next_pc优先级（异常 > mret > 跳转 > 顺序）----
    assign next_pc = (ecall_taken) ? csr_mtvec :
                 (mret_taken)  ? csr_mepc  :
                 (pc_src)      ? jalr_target : pc_plus4;

    /*    
    `ifdef SYNTHESIS
        sram imem(
            .clk(clk),
            .rst(rst),
            .raddr(pc_reg[9:2]),
            .rdata(inst),
            .wen(1'b0),
            .waddr(8'b0),
            .wdata(32'b0),
            .wmask(4'b0)
        );
    `else
        reg [31:0] imem_rdata;

        always @(posedge clk) begin
            if (rst)
                imem_rdata <= 32'b0;
            else if (state == IFU_WAIT) 
                imem_rdata <= pmem_read(pc_reg);
            end

        assign inst = imem_rdata;
    `endif
    */

    //wire pc_en = inst_valid;

    /*
    always @(posedge clk) begin
        if (rst) begin
            pc_reg <= 32'h8000_0000;
        end else if (state == IFU_WAIT) begin
            pc_reg <= next_pc;
        end
    end
    */

endmodule
