`include "defines.v"
`include "dpi.vh"

module lsu(
    input clk,
    input rst,
    input [31:0] addr,
    input [31:0] wdata_in,
    input [2:0] mem_type, //0:word, 1:half, 2:byte
    input mem_we,
    input mem_re,

    input exec_valid,
    output lsu_done,

    output load_fault,
    output store_fault,

    output reg [31:0] mem_rdata,

//ar读地址
    output [31:0] araddr,
    output        arvalid,
    input         arready,

//r读数据
    input [31:0]  rdata,
    input  [1:0]  rresp,
    input         rvalid,
    output        rready,

//aw写地址
    output [31:0] awaddr,
    output        awvalid,
    input         awready,

//w写数据
    output reg [31:0] wdata,
    output reg [3:0]  wstrb,
    output        wvalid,
    input         wready,

//b写响应
    input  [1:0]  bresp,
    input         bvalid,
    output        bready,

    output [2:0] arsize,
    output [2:0] awsize
);
    //wire [31:0] raw_rdata = mem_re ? pmem_read(addr) : 32'b0;

    wire [2:0] req_size = (mem_type == `MEM_TYPE_BYTE || mem_type == `MEM_TYPE_BYTE_U) ? 3'b000 :
                          (mem_type == `MEM_TYPE_HALF || mem_type == `MEM_TYPE_HALF_U) ? 3'b001 : 3'b010;

    assign arsize = req_size;
    assign awsize = req_size;
    
    wire [31:0] raw_rdata = rdata;

    always @(*) begin
        reg [15: 0] half_data;
        reg [7: 0] byte_data;
        mem_rdata = raw_rdata;
        half_data = 16'b0;
        byte_data = 8'b0;

        case(mem_type)
            `MEM_TYPE_WORD: mem_rdata = raw_rdata;

            `MEM_TYPE_HALF,`MEM_TYPE_HALF_U: begin
                half_data = addr[1] ? raw_rdata[31:16] : raw_rdata[15:0];
                mem_rdata = (mem_type == `MEM_TYPE_HALF)
                          ? {{16{half_data[15]}}, half_data}
                          : {16'b0, half_data};
            end
            `MEM_TYPE_BYTE,`MEM_TYPE_BYTE_U: begin
                case(addr[1:0])
                    2'b00: byte_data = raw_rdata[7:0];
                    2'b01: byte_data = raw_rdata[15:8];
                    2'b10: byte_data = raw_rdata[23:16];
                    2'b11: byte_data = raw_rdata[31:24];
                    default: byte_data = 8'b0;
                endcase
                mem_rdata = (mem_type == `MEM_TYPE_BYTE)
                          ? {{24{byte_data[7]}}, byte_data}
                          : {24'b0, byte_data};
            end

            default: mem_rdata = raw_rdata;
        endcase
    end

    // 写内存：生成掩码和数据
    //reg [3:0]  wmask;
    //reg [31:0] wdata;
    always @(*) begin
        wstrb = 4'b0000;
        wdata = 32'd0;
        if (mem_we) begin
            case(mem_type)
                `MEM_TYPE_WORD: begin
                    wstrb = 4'b1111;
                    wdata = wdata_in;
                end
                `MEM_TYPE_HALF: begin
                    wstrb = (addr[1] ? 4'b1100 : 4'b0011);
                    wdata = {wdata_in[15:0], wdata_in[15:0]};
                end
                `MEM_TYPE_BYTE: begin
                    wstrb = 4'b0001 << addr[1:0];
                    wdata = {4{wdata_in[7:0]}};
                end
                default:;
            endcase
        end
    end
/*
    // 写内存
    `ifdef SYNTHESIS
        wire [31:0] raw_rdata;
        sram dmem(
            .clk(clk),
            .rst(rst),
            .raddr(addr[9:2]),
            .rdata(raw_rdata),
            .wen(mem_we),
            .waddr(addr[9:2]),
            .wdata(wdata),
            .wmask(wstrb)
        );
    `else
        assign raw_rdata = (mem_re && inst_valid) ? pmem_read(addr) : 32'b0;
        always @(posedge clk) begin
            if (!rst) begin
                if(mem_we && inst_valid)
                    pmem_write(addr, wdata, {4'b0, wstrb});
                if((mem_we || mem_re) && inst_valid)
                    trace_mem(mem_we, addr, mem_we ? wdata : mem_rdata, {29'b0,mem_type});
            end
        end
    `endif
*/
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

    assign load_fault  = (lsu_state == LSU_READ_R)  && r_fire && (rresp != 2'b00) ;
    assign store_fault = (lsu_state == LSU_WRITE_B) && b_fire && (bresp != 2'b00) ;

    assign lsu_done = (lsu_state == LSU_IDLE) ? (exec_valid && !mem_re && !mem_we) :
                      (lsu_state == LSU_READ_R) ? r_fire :
                      (lsu_state == LSU_WRITE_B) ? b_fire : 1'b0;

    always @(posedge clk) begin
        if (rst) begin
            lsu_state <= LSU_IDLE;
            aw_done <= 1'b0;
            w_done <= 1'b0;
        end else begin
            case (lsu_state)
                LSU_IDLE: begin
                    if (exec_valid) begin
                        if (mem_re) begin
                            lsu_state <= LSU_READ_AR;
                        end else if (mem_we) begin
                            aw_done <= 1'b0;
                            w_done <= 1'b0;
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
                        aw_done <= 1'b0;
                        w_done <= 1'b0;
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

    `ifndef SYNTHESIS
        always @(posedge clk) begin
            if (!rst) begin
                if (r_fire && (rresp != 2'b00))
                    $display("\033[1;31m[Access Fault] LSU load error at addr = 0x%08x, rresp = %b\033[0m", addr, rresp);
                if (b_fire && (bresp != 2'b00))
                    $display("\033[1;31m[Access Fault] LSU store error at addr = 0x%08x, bresp = %b\033[0m", addr, bresp);
                if ((mem_we || mem_re) && lsu_done) begin
                    trace_mem(mem_we, addr, mem_we ? wdata : mem_rdata, {29'b0, mem_type});
                end
                perf_lsu_tick(
                    {29'b0, lsu_state},
                    exec_valid,
                    mem_re,
                    mem_we,
                    r_fire,
                    b_fire,
                    addr
                );
            end
        end
    `endif

    wire _unused_ok = &{1'b0, rresp, bresp};

endmodule
