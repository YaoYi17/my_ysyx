`ifndef __NPC_DPI_VH__
`define __NPC_DPI_VH__

`ifndef SYNTHESIS
import "DPI-C" function int  pmem_read(input int raddr);
import "DPI-C" function void pmem_write(input int waddr, input int wdata, input byte wmask);
import "DPI-C" function void trace_mem(input bit is_write, input int addr, input int data, input int len);
import "DPI-C" function void trace_inst(input int pc, input int inst, input int next_pc);
import "DPI-C" function void dpi_sync_state(
    input bit commit_valid,
    input int pc,
    input int mstatus,
    input int mtvec,
    input int mepc,
    input int mcause
);
import "DPI-C" function void dpi_sync_gpr(input int idx, input int val);
`endif

`endif
