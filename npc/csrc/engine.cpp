#include "common.h"
#include "sdb.h"

bool is_ebreak_hit = false;
extern "C" void set_npc_state(int state){
    is_ebreak_hit = true;
}
void print_summary() {
    printf("\n========== Simulation Summary ==========\n");
    if (is_ebreak_hit) {
        uint32_t a0_val = top->a0_debug;
        printf("[NPC Info] Hit EBREAK at PC = 0x%08x\n", top->pc);

        if (a0_val == 0) {
            printf("\33[1;32mHIT GOOD TRAP\33[0m (Success!)\n");
        } else {
            printf("\33[1;31mHIT BAD TRAP\33[0m (Fail! Exit code: %d)\n", a0_val);
            display_iringbuf(); // 失败时显示指令序列
        }
    }
    printf("Final stats - Cycles: %d, Time steps: %d\n", cycles_count, main_time);
    printf("========================================\n");
}

extern "C" void cpu_exec(uint64_t n) {
    for (; n > 0; n--) {
        top->clk = 0; top->eval();
        if (dump_wave && tfp) tfp->dump(main_time++);
        
        top->clk = 1; top->eval();
        if (dump_wave && tfp) tfp->dump(main_time++);

        cycles_count++;

        // 检查 ebreak
        if (is_ebreak_hit) {
            print_summary();
            if(dump_wave && tfp) { tfp->close(); }
            cs_close(&capstone_handle);
            exit(0);
            
        }

        // 检查监视点
        if (check_watchpoints()) {
            printf("[NPC] Execution halted due to watchpoint.\n");
            return; // 发现变化，立即返回 sdb_mainloop
        }
    }
}