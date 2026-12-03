#include "common.h"

extern bool ftrace_enabled;
extern bool diff_skip;

#define MAX_IRINGBUF 16
typedef struct {
    uint32_t pc;
    uint32_t inst;
} ItraceNode;

ItraceNode iringbuf[MAX_IRINGBUF];
int p_iringbuf = 0;

extern "C" void trace_inst(int pc, int inst, int next_pc) {

    static uint32_t last_pc = 0xffffffff;
    if((uint32_t)pc == last_pc) return;
    last_pc = (uint32_t)pc;

    // 记录到环形缓冲区
    iringbuf[p_iringbuf].pc = (uint32_t)pc;
    iringbuf[p_iringbuf].inst = (uint32_t)inst;
    p_iringbuf = (p_iringbuf + 1) % MAX_IRINGBUF;
   
    uint32_t opcode = (uint32_t)inst & 0x7f;
    bool is_jump = (opcode == 0x6f || opcode == 0x67);

    if(!trace_on && !ftrace_enabled) return;

    cs_insn *insn;
    size_t count = cs_disasm(capstone_handle, (uint8_t *)&inst, 4, (uint32_t)pc, 0, &insn);

    if(count > 0){
        if(trace_on){
            printf("\033[1;36m[Itrace]\033[0m  0x%08x: %08x  %s %s\n", (uint32_t)pc, (uint32_t)inst, insn[0].mnemonic, insn[0].op_str);
        }
        if(ftrace_enabled && is_jump){ 
            handle_ftrace((uint32_t)pc, (uint32_t)inst, &insn[0], (uint32_t)next_pc);
        }    
        cs_free(insn, count);
    }
}

extern "C" void trace_mem(bool is_write, int addr, int data, int len) {
    uint32_t paddr = (uint32_t)addr;
    bool in_mrom = (paddr - 0x20000000u < 0x1000u);
    bool in_sram = (paddr - 0x0f000000u < 0x2000u);
    if (!in_mrom && !in_sram) {
        diff_skip = true; 
    }
    if(trace_on){
        const char *type = (len == 0) ? "word" : (len == 1 ? "half" : "byte");
        printf("[Mtrace] %s %s at 0x%08x, data: 0x%08x\n", is_write ? "\033[1;31mWrite\033[0m" : "\033[1;32mRead \033[0m", type, addr, data);
    }
}

void display_iringbuf() {
    printf("\n--- Instruction Ring Buffer (Last %d instructions) ---\n", MAX_IRINGBUF);
    cs_insn *insn;
    for (int i = 0; i < MAX_IRINGBUF; i++) {
        int idx = (p_iringbuf + i) % MAX_IRINGBUF;
        if (iringbuf[idx].pc == 0) continue;

        size_t count = cs_disasm(capstone_handle, (uint8_t *)&iringbuf[idx].inst, 4, iringbuf[idx].pc, 0, &insn);
        if (count > 0) {
            printf("%s 0x%08x: %08x  %s %s\n", 
                (i == MAX_IRINGBUF - 1) ? "-->" : "   ", 
                iringbuf[idx].pc, iringbuf[idx].inst, insn[0].mnemonic, insn[0].op_str);
            cs_free(insn, count);
        }
    }
}
