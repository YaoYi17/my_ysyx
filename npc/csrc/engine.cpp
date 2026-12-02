#include "common.h"
#include "sdb.h"
#include <dlfcn.h>

#define MAX_STALL_CYCLES 10000

extern bool ftrace_enabled;
extern csh capstone_handle;

SimCPUState sim_cpu = {};

extern "C" void dpi_sync_state(bool commit_valid, int pc, int mstatus, int mtvec, int mepc, int mcause) {
    sim_cpu.commit_valid = commit_valid;
    sim_cpu.pc           = (uint32_t)pc;
    sim_cpu.csr_mstatus  = (uint32_t)mstatus;
    sim_cpu.csr_mtvec    = (uint32_t)mtvec;
    sim_cpu.csr_mepc     = (uint32_t)mepc;
    sim_cpu.csr_mcause   = (uint32_t)mcause;
}

extern "C" void dpi_sync_gpr(int idx, int val) {
    if (idx >= 0 && idx < 16) sim_cpu.gpr[idx] = (uint32_t)val;
}

bool is_ebreak_hit = false;
extern "C" void set_npc_state(int state){
    is_ebreak_hit = true;
}
void print_summary() {
    printf("\n========== Simulation Summary ==========\n");
    if (is_ebreak_hit) {
        uint32_t a0_val = sim_cpu.gpr[10]; 
        printf("[NPC Info] Hit EBREAK at PC = 0x%08x\n", sim_cpu.pc);

        if (a0_val == 0) {
            printf("\33[1;32mHIT GOOD TRAP\33[0m (Success!)\n");
        } else {
            printf("\33[1;31mHIT BAD TRAP\33[0m (Fail! Exit code: %d)\n", a0_val);
            display_iringbuf(); 
        }
    }
    printf("Final stats - Cycles: %d, Time steps: %d\n", cycles_count, main_time);
    printf("========================================\n");
}

void checkregs(diff_context_t *ref_regs, uint32_t pc){
    bool mismatch = false;

    if(sim_cpu.pc != ref_regs->pc){
        printf("\33[1;31m[DiffTest] PC mismatch NPC: 0x%08x | REF: 0x%08x \33[0m\n",sim_cpu.pc, ref_regs->pc);
        mismatch = true;
    }
    for (int i = 0; i < 16; i++){
        uint32_t dut_val = sim_cpu.gpr[i];
        if(dut_val != ref_regs->gpr[i]){
            printf("\33[1;31m[DiffTest] GPR[%d] mismatch at PC 0x%08x !\n", i, sim_cpu.pc);
            printf("Expected 0x%08x, got 0x%08x\33[0m\n", ref_regs->gpr[i], dut_val);
            mismatch = true;
        }
    }
    uint32_t dut_mstatus = sim_cpu.csr_mstatus;
    uint32_t dut_mtvec   = sim_cpu.csr_mtvec;
    uint32_t dut_mepc    = sim_cpu.csr_mepc;
    uint32_t dut_mcause  = sim_cpu.csr_mcause;
    
    if(dut_mstatus != ref_regs->csr_mstatus){
        printf("[DiffTest] mstatus mismatch at PC 0x%08x: DUT=0x%08x REF=0x%08x\n",pc, dut_mstatus, ref_regs->csr_mstatus);
        mismatch = true;
    }

    if(dut_mtvec != ref_regs->csr_mtvec){
        printf("[DiffTest] mtvec mismatch at PC 0x%08x: DUT=0x%08x REF=0x%08x\n",pc, dut_mtvec, ref_regs->csr_mtvec);
        mismatch = true;
    }

    if(dut_mepc != ref_regs->csr_mepc){
        printf("[DiffTest] mepc mismatch at PC 0x%08x: DUT=0x%08x REF=0x%08x\n",pc, dut_mepc, ref_regs->csr_mepc);
        mismatch = true;
    }

    if(dut_mcause != ref_regs->csr_mcause){
        printf("[DiffTest] mcause mismatch at PC 0x%08x: DUT=0x%08x REF=0x%08x\n",pc, dut_mcause, ref_regs->csr_mcause);
        mismatch = true;
    }

    if(mismatch){
        printf("\33[1;31m[DiffTest] Error detected! Dumping trace before exit...\33[0m\n");
        display_iringbuf();

        fflush(stdout);
        if (dump_wave && tfp) tfp->close();
        cs_close(&capstone_handle);
        exit(1);
    }
}

void difftest_step(){
    diff_context_t ref_regs;

    ref_difftest_exec(1);
    ref_difftest_regcpy(&ref_regs, false);
    checkregs(&ref_regs, sim_cpu.pc);
}

void decode_and_ftrace(uint32_t pc, uint32_t inst, uint32_t next_pc){ 
    cs_insn *insn = NULL;

    size_t count = cs_disasm(capstone_handle, (uint8_t *)&inst, 4, pc, 1, &insn);
    if(count > 0){
        handle_ftrace(pc, inst, insn, next_pc);
        cs_free(insn, count);
    }
}

extern bool diff_skip;

static void finishi_sim(int code){
    print_summary();
    if (dump_wave && tfp) { tfp->close(); }
    cs_close(&capstone_handle);
    exit(code);
}

extern "C" void cpu_exec(uint64_t n) {
    //static uint32_t last_pc = 0;

    uint64_t stall_cycles = 0; 

    while (n > 0) {

        top->clock = 1; top->eval();
        if (dump_wave && tfp) tfp->dump(main_time++);
        
        top->clock = 0; top->eval();
        if (dump_wave && tfp) tfp->dump(main_time++);
        
        cycles_count++;
        
        if(is_ebreak_hit) {
            finishi_sim(sim_cpu.gpr[10] == 0 ? 0 : 1);
        }

        if(!sim_cpu.commit_valid){
            stall_cycles++;
            if(stall_cycles > MAX_STALL_CYCLES){
                printf("[NPC] Deadlock: no instruction committed for %d cycles, pc = 0x%08x\n",MAX_STALL_CYCLES, sim_cpu.pc);
                finishi_sim(1);
            }
            continue;
        }
        
        stall_cycles = 0;
        n--;

        if(difftest_enabled) {
            if(diff_skip){
                diff_context_t ctx;
                for (int i = 0; i < 16; i++) {
                    ctx.gpr[i] = sim_cpu.gpr[i];
                }
                ctx.pc = sim_cpu.pc;
                ctx.csr_mstatus = sim_cpu.csr_mstatus;
                ctx.csr_mtvec   = sim_cpu.csr_mtvec;
                ctx.csr_mepc    = sim_cpu.csr_mepc;
                ctx.csr_mcause  = sim_cpu.csr_mcause;

                ref_difftest_regcpy(&ctx, true);
                diff_skip = false;
            }
            else{
                difftest_step();
            }
        }

        if (check_watchpoints()) {
            printf("[NPC] Execution halted due to watchpoint.\n");
            return; 
        }
    }
}
