`ifndef __NPC_DPI_VH__
`define __NPC_DPI_VH__

`ifndef SYNTHESIS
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
import "DPI-C" function void set_npc_state(input int state);

import "DPI-C" function void perf_ifu_tick(
    input int state,
    input bit ar_fire,
    input bit r_fire,
    input bit is_drop,
    input bit rvalid,
    input int pc
);

import "DPI-C" function void perf_lsu_tick(
    input int lsu_state,
    input bit exec_valid,
    input bit mem_re,
    input bit mem_we,
    input bit r_fire,
    input bit b_fire,
    input int addr
);

import "DPI-C" function void perf_icache_tick(
    input int state,
    input bit ar_fire,
    input bit r_fire,
    input bit cacheable,
    input bit hit,
    input int araddr
);

import "DPI-C" function void difftest_skip_mmio();

`endif

`endif
