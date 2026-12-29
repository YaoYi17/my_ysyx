#include "common.h"
#include "memory.h"

#define MAX_IRINGBUF 16

struct ItraceNode {
    uint32_t pc;
    uint32_t inst;
};

static ItraceNode iringbuf[MAX_IRINGBUF];
static int        p_iringbuf = 0;

void itrace_record(uint32_t pc, uint32_t inst, uint32_t next_pc) {
    iringbuf[p_iringbuf].pc   = pc;
    iringbuf[p_iringbuf].inst = inst;
    p_iringbuf = (p_iringbuf + 1) % MAX_IRINGBUF;

    uint32_t opcode  = inst & 0x7fu;
    bool     is_jump = (opcode == 0x6fu || opcode == 0x67u);

    if (!trace_on && !(ftrace_enabled && is_jump)) return;

#ifdef ENABLE_CAPSTONE
    cs_insn *insn = nullptr;
    size_t count = cs_disasm(capstone_handle, (uint8_t *)&inst, 4, pc, 0, &insn);
    if (count > 0) {
        if (trace_on) {
            printf(ANSI_FG_CYAN "[Itrace]" ANSI_NONE "  0x%08x: %08x  %s %s\n",
                   pc, inst, insn[0].mnemonic, insn[0].op_str);
        }
        if (ftrace_enabled && is_jump) {
            handle_ftrace(pc, inst, next_pc);
        }
        cs_free(insn, count);
    }
#else
    if (trace_on) {
        printf(ANSI_FG_CYAN "[Itrace]" ANSI_NONE "  0x%08x: %08x\n", pc, inst);
    }
    if (ftrace_enabled && is_jump) {
        handle_ftrace(pc, inst, next_pc);
    }
#endif
}

void mtrace_record(bool is_write, uint32_t addr, uint32_t data, int len) {
    if (trace_on) {
        const char *type = "unknown";
        switch (len) {
            case 0: type = "word";   break;
            case 1: type = "half";   break;
            case 2: type = "byte";   break;
            case 3: type = "byte_u"; break;
            case 4: type = "half_u"; break;
            default: break;
        }
        printf("[Mtrace] %s %s at 0x%08x, data: 0x%08x\n",
               is_write ? ANSI_FG_RED "Write" ANSI_NONE : ANSI_FG_GREEN "Read " ANSI_NONE,
               type, addr, data);
    }
}

void display_iringbuf() {
    printf("\n--- Instruction Ring Buffer (Last %d instructions) ---\n", MAX_IRINGBUF);
#ifdef ENABLE_CAPSTONE
    cs_insn *insn = nullptr;
#endif
    for (int i = 0; i < MAX_IRINGBUF; i++) {
        int idx = (p_iringbuf + i) % MAX_IRINGBUF;
        if (iringbuf[idx].pc == 0) continue;

#ifdef ENABLE_CAPSTONE
        size_t count = cs_disasm(capstone_handle, (uint8_t *)&iringbuf[idx].inst, 4, iringbuf[idx].pc, 0, &insn);
        if (count > 0) {
            printf("%s 0x%08x: %08x  %s %s\n",
                   (i == MAX_IRINGBUF - 1) ? "-->" : "   ",
                   iringbuf[idx].pc, iringbuf[idx].inst, insn[0].mnemonic, insn[0].op_str);
            cs_free(insn, count);
        }
#else
        printf("%s 0x%08x: %08x\n",
               (i == MAX_IRINGBUF - 1) ? "-->" : "   ",
               iringbuf[idx].pc, iringbuf[idx].inst);
#endif
    }
}
