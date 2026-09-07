`include "defines.v"

//import "DPI-C" function int  pmem_read(input int raddr);
//import "DPI-C" function void pmem_write(input int waddr, input int wdata, input byte wmask);
//import "DPI-C" function void trace_mem(input bit is_write, input int addr, input int data, input int len);
//import "DPI-C" function void trace_inst(input int pc, input int inst, input int next_pc);

`include "dpi.vh"

module top(
    input clk,
    input rst,
    output [31:0] pc,
    output pc_src_debug,

    output [31:0] inst,
    output [31:0] next_pc,

    output [31:0] rs1_data_debug,
    output [31:0] a0_debug, // 添加 a0 调试输出

    output [31:0] csr_mtvec_diff,
    output [31:0] csr_mepc_diff,
    output [31:0] csr_mcause_diff,
    output [31:0] csr_mstatus_diff,

    output [31:0] gpr [15:0]
);
    //reg  [31:0] pc_reg;
    wire [3:0]  rs1_addr, rs2_addr, rd_addr;
    wire [31:0] rs1_data, rs2_data; //imm;
    wire [31:0] alu_in1, alu_in2, alu_res;
    wire [3:0]  alu_op;
    wire        reg_write_en;
    wire        pc_src; //1 跳转 , 0 PC+4
    wire [1:0]  wb_src; //1 写回 PC+4 , 0 写回 ALU 结果

    wire [11:0] csr_addr;
    wire        csr_write_en;

    wire        ecall_taken;
    wire        mret_taken;
    wire [2:0]  csr_funct3;

    //reg [31:0]  csr_mtvec;
    //reg [31:0]  csr_mepc;
    //reg [31:0]  csr_mcause;
    //reg [31:0]  csr_mstatus;

    //wire [31:0] mem_addr;
    //wire [31:0] mem_wdata;
    wire        mem_we;
    wire [2:0]  mem_type; //0:word, 1:half, 2:byte
    wire        mem_re;
    //wire        alu_zero;

    // ----PC logic----
    wire [31:0] pc_plus4    = pc + 4;
    wire [31:0] jalr_target = alu_res & 32'hfffffffe;

    //always @(posedge clk) begin
    //    if (rst) begin
    //    pc_reg <= 32'h80000000;
    //    end else begin
    //        pc_reg <= next_pc;
    //    end
    //end

    // ---- 取指 (IFU)----
    //assign pc = pc_reg;
    //assign next_pc = ecall_taken ? csr_mtvec :
    //                  mret_taken  ? csr_mepc  :
    //                  pc_src      ? jalr_target : pc_plus4;
    //assign inst = pmem_read(pc_reg);
    ifu my_ifu(
        .clk(clk),
        .rst(rst),
        .pc_src(pc_src),
        .jalr_target(jalr_target),
        .ecall_taken(ecall_taken),
        .mret_taken(mret_taken),
        .csr_mtvec(csr_mtvec),
        .csr_mepc(csr_mepc),

        .pc(pc),
        .inst(inst),
        .next_pc(next_pc)
    );

    // ---- 译码 (IDU) ----
    idu my_idu(
        .inst(inst),
        .rs1_data(rs1_data),
        .rs2_data(rs2_data),
        .pc(pc),
        .rs1_addr(rs1_addr),
        .rs2_addr(rs2_addr),
        .rd_addr(rd_addr),
        //.imm(imm),
        .alu_op(alu_op),
        .reg_write_en(reg_write_en),
        .alu_in1(alu_in1),
        .alu_in2(alu_in2),
        .pc_src(pc_src),
        .wb_src(wb_src),
        .mem_write_en(mem_we),
        .mem_read_en(mem_re),
        .mem_type(mem_type),
        .csr_addr(csr_addr),
        .csr_write_en(csr_write_en),
        .ecall_taken(ecall_taken),
        .mret_taken(mret_taken),
        .csr_funct3(csr_funct3)
    );

    // ---- mcycle 计数器 ----
    //reg [63:0] mcycle;
    //always @(posedge clk) begin
    //    if (rst) mcycle <= 64'b0;
    //    else mcycle <= mcycle + 1;
    //end

    // ---- CSR 读 ----
    //wire [31:0] csr_rdata;
    //assign csr_rdata = (csr_addr == `CSR_MCYCLE)    ? mcycle[31:0] : 
    //                   (csr_addr == `CSR_MCYCLEH)   ? mcycle[63:32]:
    //                   (csr_addr == `CSR_MVENDORID) ? 32'h79737978 :
    //                   (csr_addr == `CSR_MARCHID)   ? 32'h0150be98 :
    //                   (csr_addr == `CSR_MTVEC)     ? csr_mtvec    :
    //                   (csr_addr == `CSR_MEPC)      ? csr_mepc     :
    //                   (csr_addr == `CSR_MCAUSE)    ? csr_mcause   :
    //                   (csr_addr == `CSR_MSTATUS)   ? csr_mstatus  :
    //                   32'b0;

    // ---- ALU in2 覆盖(CSR 指令时用 csr_rdata 代替) ----
    wire is_csrrw = (csr_funct3 == `F3_CSRRW) && (wb_src == `WB_CSR);
    wire [31:0] alu_in2_actual = is_csrrw ? 32'b0: (wb_src == `WB_CSR) ? csr_rdata : alu_in2;

    // ---- 执行 (ALU) ----
    alu my_alu(
        .alu_in1(alu_in1),
        .alu_in2(alu_in2_actual),
        .alu_op(alu_op),
        .alu_res(alu_res)
        //.alu_zero(alu_zero)
    );
    //assign alu_res = alu_in1 + alu_in2;


    // ---- 内存访问 (MEM) ----
    //wire [31:0] raw_rdata = mem_re ? pmem_read(alu_res) : 32'b0;
    //reg [31:0] mem_rdata;

    // 读内存：处理符号位扩展 (LB/LH/LW)
    //always @(*) begin
    //    reg [15:0] half_data;
    //    reg [7:0] byte_data;

    //    mem_rdata = raw_rdata;
    //    half_data = 16'b0;
    //    byte_data = 8'b0;

    //    case(mem_type)
    //        `MEM_TYPE_WORD: begin
    //            mem_rdata = raw_rdata;
    //        end

    //        `MEM_TYPE_HALF,`MEM_TYPE_HALF_U: begin
    //            half_data = alu_res[1] ? raw_rdata[31:16] : raw_rdata[15:0];
    //            if (mem_type == `MEM_TYPE_HALF)
    //                mem_rdata = {{16{half_data[15]}}, half_data};
    //            else
    //                mem_rdata = {16'b0, half_data};
    //        end
    //        `MEM_TYPE_BYTE,`MEM_TYPE_BYTE_U: begin
    //            case(alu_res[1:0])
    //                2'b00: byte_data = raw_rdata[7:0];
    //                2'b01: byte_data = raw_rdata[15:8];
    //                2'b10: byte_data = raw_rdata[23:16];
    //                2'b11: byte_data = raw_rdata[31:24];
    //                default: byte_data = 8'b0;
    //            endcase
    //            if (mem_type == `MEM_TYPE_BYTE)
    //                mem_rdata = {{24{byte_data[7]}}, byte_data};
    //            else
    //                mem_rdata = {24'b0, byte_data};
    //       end
          
    //        default: mem_rdata = raw_rdata;
    //    endcase
    //end


    // 写内存：生成掩码和数据
    //reg [3:0] wmask;
    //reg [31:0] wdata;

    //always @(*)begin
    //    wmask = 4'b0000;
    //    wdata = 32'd0;
    //    if(mem_we) begin
    //        case(mem_type)
    //            `MEM_TYPE_WORD: begin
    //                wmask = 4'b1111;
    //                wdata = rs2_data;
    //            end
    //            `MEM_TYPE_HALF: begin
    //                wmask = (alu_res[1] ? 4'b1100 : 4'b0011);
    //                wdata = {rs2_data[15:0],rs2_data[15:0]};
    //            end
    //            `MEM_TYPE_BYTE: begin
    //                wmask = 4'b0001 << alu_res[1:0];
    //                wdata = {4{rs2_data[7:0]}};
    //            end
    //            default:;
    //        endcase
    //    end
    //end

    //always @(posedge clk) begin
    //    if (!rst && mem_we) begin
    //    pmem_write(alu_res, wdata, {4'b0,wmask});
    //end
//end


    // ---- 写回 (WB) ----
    //reg [31:0] final_wb_data;

    //always @(*) begin
    //    case(wb_src)
    //        `WB_ALU:final_wb_data = alu_res;
    //        `WB_PC :final_wb_data = pc_plus4;
    //        `WB_MEM:final_wb_data = mem_rdata;
    //        `WB_CSR:final_wb_data = csr_rdata; // rd = 旧 CSR 值
    //        default:final_wb_data = alu_res;
    //    endcase
    //end

    // ---- CSR 写 ----
    //always @(posedge clk) begin
    //    if(rst)begin
    //        csr_mtvec   <= 32'b0;
    //        csr_mcause  <= 32'b0;
    //        csr_mepc    <= 32'b0;
    //        csr_mstatus <= 32'h1800;
    //    end else begin
    //        if (ecall_taken) begin
    //            csr_mepc   <= pc;
    //            csr_mcause <= 32'd11;
    //            csr_mstatus <= {csr_mstatus[31:13], 2'b11, csr_mstatus[10:8],csr_mstatus[3], csr_mstatus[6:4], 1'b0, csr_mstatus[2:0]};
    //        end
    //        else if (mret_taken) begin
    //            csr_mstatus <= {csr_mstatus[31:13], 2'b00, csr_mstatus[10:8],1'b1, csr_mstatus[6:4], csr_mstatus[7], csr_mstatus[2:0]};
    //        end
    //        else if (csr_write_en) begin
    //            case (csr_addr)
    //                `CSR_MCYCLE:  mcycle[31:0]  <= alu_res;
    //                `CSR_MCYCLEH: mcycle[63:32] <= alu_res;
    //                `CSR_MTVEC:   csr_mtvec     <= alu_res;
    //                `CSR_MEPC:    csr_mepc       <= alu_res;
    //                `CSR_MCAUSE:  csr_mcause    <= alu_res;
    //                `CSR_MSTATUS: csr_mstatus   <= alu_res;
    //                default:;
    //            endcase
    //        end
    //    end
    //end

    // ---- 访存 (LSU) ----
wire [31:0] mem_rdata;
lsu my_lsu(
    .clk(clk),
    .rst(rst),
    .addr(alu_res),
    .wdata_in(rs2_data),
    .mem_type(mem_type),
    .mem_we(mem_we),
    .mem_re(mem_re),
    .mem_rdata(mem_rdata)
);

// ---- CSR ----
wire [31:0] csr_rdata;
wire [31:0] csr_mtvec, csr_mepc, csr_mcause, csr_mstatus;
csr my_csr(
    .clk(clk),
    .rst(rst),
    .csr_addr(csr_addr),
    .csr_write_en(csr_write_en),
    .ecall_taken(ecall_taken),
    .mret_taken(mret_taken),
    .pc(pc),
    .alu_res(alu_res),
    .csr_rdata(csr_rdata),
    .csr_mtvec(csr_mtvec),
    .csr_mepc(csr_mepc),
    .csr_mcause(csr_mcause),
    .csr_mstatus(csr_mstatus)
);

// ---- 写回 (WBU) ----
wire [31:0] final_wb_data;
wbu my_wbu(
    .wb_src(wb_src),
    .alu_res(alu_res),
    .pc_plus4(pc_plus4),
    .mem_rdata(mem_rdata),
    .csr_rdata(csr_rdata),
    .final_wb_data(final_wb_data)
);

    RegisterFile my_rf(
        .clk(clk),
        .wdata(final_wb_data),
        .waddr(rd_addr),
        .wen(reg_write_en),
        .raddr1(rs1_addr),
        .raddr2(rs2_addr),
        .rdata1(rs1_data),
        .rdata2(rs2_data),
        .gpr(gpr)
    );

    // ---- Debug and Trace ----
    assign pc_src_debug = pc_src;
    assign rs1_data_debug = rs1_data;
    assign a0_debug = gpr[10]; // a0 

    assign csr_mstatus_diff = csr_mstatus;
    assign csr_mepc_diff    = csr_mepc;
    assign csr_mcause_diff  = csr_mcause;
    assign csr_mtvec_diff   = csr_mtvec;

    always @(posedge clk) begin
        if(!rst) begin
            trace_inst(pc, inst, next_pc);
            //if(mem_we || mem_re) begin
            //trace_mem(mem_we, alu_res, mem_we ? wdata : mem_rdata, {29'b0,mem_type});
            //end
        end
    end

endmodule
