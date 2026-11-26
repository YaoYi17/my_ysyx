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

    localparam IROM_IDLE = 2'b00;
    localparam IROM_RESP = 2'b01;
    localparam IROM_BUSY = 2'b10;

    reg [1:0] state;

    reg [3:0] dlay;

    reg [3:0] lfsr;
    
    assign addr_ready = (state == IROM_IDLE);
    assign inst_valid = (state == IROM_RESP);

    always @(posedge clk) begin
        if (rst) begin
            lfsr <= 4'b0001;
        end else begin
            lfsr <= {lfsr[2:0], lfsr[3] ^ lfsr[2]};
        end
    end

    always @(posedge clk) begin
        if (rst) begin
            inst <= 32'b0;
            state <= IROM_IDLE;
            dlay <= 4'b0;
        end else begin
            case (state)
                IROM_IDLE: begin
                    if (addr_valid && addr_ready) begin
                        inst <= pmem_read(addr);
                        state <= IROM_BUSY;
                        dlay <= lfsr; 
                    end
                end
                IROM_RESP: begin
                    if (inst_valid && inst_ready)begin
                        state <= IROM_IDLE;
                    end
                end
                IROM_BUSY: begin
                    if (dlay != 4'b0) begin
                        dlay <= dlay - 1;
                    end else begin
                        state <= IROM_RESP;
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
