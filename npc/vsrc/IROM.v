`include "defines.v"
`include "dpi.vh"

module IROM(
    input clk,
    input rst,

    // 请求通道
    input [31:0] addr,
    input        addr_valid,   
    output       addr_ready,

    //响应通道
    output reg [31:0] inst,
    output            inst_valid,    
    input             inst_ready
);

    localparam IROM_IDLE = 1'b0;
    localparam IROM_RESP = 1'b1;

    reg state;

    assign addr_ready = (state == IROM_IDLE);
    assign inst_valid = (state == IROM_RESP);

    always @(posedge clk) begin
        if (rst) begin
            inst <= 32'b0;
            state <= IROM_IDLE;
        end else begin
            case (state)
                IROM_IDLE: begin
                    if (addr_valid && addr_ready) begin
                        inst <= pmem_read(addr);
                        state <= IROM_RESP;
                    end
                end
                IROM_RESP: begin
                    if (inst_valid && inst_ready)begin
                        state <= IROM_IDLE;
                    end
                end
                default : begin
                    inst <= 32'b0;
                    state <= IROM_IDLE;
                end
            endcase
        end
    end

endmodule
