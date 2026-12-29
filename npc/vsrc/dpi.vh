`ifndef ysyx_25110285___NPC_DPI_VH__
`define ysyx_25110285___NPC_DPI_VH__

`ifdef NPC_DPI
import "DPI-C" function void trace_mem(input bit is_write, input int addr, input int data, input int len);
import "DPI-C" function void trace_inst(input int pc, input int inst, input int next_pc);
import "DPI-C" function void perf_commit_inst(input int pc, input int inst, input int next_pc);
import "DPI-C" function void dpi_sync_state(
    input bit commit_valid,
    input int commit_pc,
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
    input int araddr,
    input int offset_w,
    input int index_w
);

import "DPI-C" function void perf_pipe_tick(
    input bit if_to_id_valid,
    input bit if_to_id_ready,
    input bit ifu_in_idle,
    input bit ifu_drop_resp,
    input int ifu_inflight_pc,

    input bit id_valid,
    input bit id_hazard_stall,
    input bit raw_ex,
    input bit ex_is_load,
    input bit raw_ls,
    input bit ls_is_load,
    input bit raw_wb,
    input bit csr_hazard,
    input bit id_to_ex_valid,
    input bit id_to_ex_ready,

    input bit ex_valid,
    input bit ex_to_ls_ready,

    input bit ls_valid,
    input bit ls_to_wb_valid,
    input bit ls_to_wb_ready,
    input bit ls_is_store,
    input bit ls_is_branch,
    input bit ls_pc_src,
    input bit ls_exc_taken,

    input bit ls_flush,
    input bit ex_flush,
    input int flush_cause,

    input bit wb_valid
);

import "DPI-C" function void perf_arb_tick(
    input int arb_state,
    input bit m0_req,
    input bit m1_req,
    input bit choose_m1
);

import "DPI-C" function void difftest_skip_mmio();

`endif

`endif
