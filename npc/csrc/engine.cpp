#include "common.h"
#include "sdb.h"

#ifndef NPC_SIM
    #include <nvboard.h>
#endif

#include "perf.h"

#define MAX_STALL_CYCLES 100000

SimCPUState sim_cpu       = {};
bool        is_ebreak_hit = false;

void print_summary() {
    printf("\n========== Simulation Summary ==========\n");
    if (is_ebreak_hit) {
        uint32_t a0_val = sim_cpu.gpr[10];
        printf("[NPC Info] Hit EBREAK at PC = 0x%08x\n", sim_cpu.commit_pc);
        if (a0_val == 0) {
            printf(ANSI_FG_GREEN "HIT GOOD TRAP" ANSI_NONE " (Success!)\n");
        } else {
            printf(ANSI_FG_RED "HIT BAD TRAP" ANSI_NONE " (Fail! Exit code: %u)\n", a0_val);
            display_iringbuf();
        }
    }
    double ipc = (cycles_count > 0) ? (double)inst_count / (double)cycles_count : 0.0;
    double cpi = (inst_count > 0)   ? (double)cycles_count / (double)inst_count : 0.0;
    printf("Final stats - Cycles: %" PRIu64 ", Instructions: %" PRIu64 ", Time steps: %" PRIu64 "\n",
           cycles_count, inst_count, main_time);
    printf("Performance - IPC: %.6f, CPI: %.6f\n", ipc, cpi);
    printf("========================================\n");
    perf_print();
}

void cleanup_sim() {
    perf_trace_close();
    perf_mtrace_close();
    perf_btrace_close();

    #ifndef NPC_SIM
    if(use_nvboard) nvboard_quit();
    #endif

#ifdef ENABLE_WAVE
    if (tfp) {
        tfp->close();
        delete tfp;
        tfp = nullptr;
    }
#endif
    if (top) {
        delete top;
        top = nullptr;
    }
#ifdef ENABLE_CAPSTONE
    if (capstone_handle) {
        cs_close(&capstone_handle);
        capstone_handle = 0;
    }
#endif
}

[[noreturn]] void finish_sim(int code) {
    print_summary();
    cleanup_sim();
    exit(code);
}

void cpu_exec(uint64_t n) {
    uint64_t stall_cycles = 0;

    while (n > 0) {
        #ifndef NPC_SIM
        if (use_nvboard) nvboard_update();
        #endif

        top->clock = 1;
        top->eval();
#ifdef ENABLE_WAVE
        if (dump_wave && tfp) tfp->dump(main_time++);
#endif

        top->clock = 0;
        top->eval();
#ifdef ENABLE_WAVE
        if (dump_wave && tfp) tfp->dump(main_time++);
#endif

        cycles_count++;

        if (is_ebreak_hit) {
            inst_count++;
            finish_sim(sim_cpu.gpr[10] == 0 ? 0 : 1);
        }

        if (!sim_cpu.commit_valid) {
            stall_cycles++;
            if (stall_cycles > MAX_STALL_CYCLES) {
                printf(ANSI_FG_RED "[NPC] Deadlock: no instruction committed for %d cycles, pc = 0x%08x" ANSI_NONE "\n",
                       MAX_STALL_CYCLES, sim_cpu.pc);
                display_iringbuf();
                finish_sim(1);
            }
            continue;
        }

        stall_cycles = 0;
        inst_count++;
        n--;

        difftest_step();

        if (check_watchpoints()) {
            printf("[NPC] Execution halted due to watchpoint.\n");
            return;
        }
    }
}
