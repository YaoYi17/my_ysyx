#include "common.h"
#include "memory.h"
#include <assert.h>
#include <dlfcn.h>

struct diff_context_t {
    uint32_t gpr[16];
    uint32_t pc;
    uint32_t csr_mstatus;
    uint32_t csr_mtvec;
    uint32_t csr_mepc;
    uint32_t csr_mcause;
};

static void (*ref_difftest_memcpy)(uint32_t addr, void *buf, size_t n, bool direction) = nullptr;
static void (*ref_difftest_regcpy)(void *dut, bool direction) = nullptr;
static void (*ref_difftest_exec)(uint64_t n) = nullptr;
static void (*ref_difftest_init)(int port) = nullptr;

static bool difftest_enabled = false;
static bool diff_skip        = false;

void difftest_skip_ref() {
    diff_skip = true;
}

void init_difftest(const char *so_file, long img_size) {
    assert(so_file != nullptr);

    void *handle = dlopen(so_file, RTLD_LAZY);
    if (!handle) {
        panic("Error loading DiffTest SO '%s': %s", so_file, dlerror());
    }

    ref_difftest_memcpy = (void (*)(uint32_t, void *, size_t, bool))dlsym(handle, "difftest_memcpy");
    ref_difftest_regcpy = (void (*)(void *, bool))dlsym(handle, "difftest_regcpy");
    ref_difftest_exec   = (void (*)(uint64_t))dlsym(handle, "difftest_exec");
    ref_difftest_init   = (void (*)(int))dlsym(handle, "difftest_init");
    assert(ref_difftest_memcpy && ref_difftest_regcpy && ref_difftest_exec && ref_difftest_init);

    ref_difftest_init(1234);

    #ifdef NPC_SIM
        const paddr_t entry_base = PMEM_BASE;
    #else
        const paddr_t entry_base = FLASH_BASE;
    #endif
    uint8_t *img = guest_to_host(entry_base);
    assert(img != nullptr);
    ref_difftest_memcpy(entry_base, img, (size_t)img_size, true);

    diff_context_t ctx = {};
    ctx.pc          = entry_base;
    ctx.csr_mstatus = 0x1800;

    ref_difftest_regcpy(&ctx, true);
    difftest_enabled = true;
}

static void checkregs(const diff_context_t *ref, uint32_t pc) {
    bool mismatch = false;

    if (sim_cpu.pc != ref->pc) {
        printf(ANSI_FG_RED "[DiffTest] PC mismatch after inst at 0x%08x: NPC=0x%08x | REF=0x%08x" ANSI_NONE "\n",
               pc, sim_cpu.pc, ref->pc);
        mismatch = true;
    }

    for (int i = 0; i < 16; i++) {
        if (sim_cpu.gpr[i] != ref->gpr[i]) {
            printf(ANSI_FG_RED "[DiffTest] GPR[%d] mismatch at PC 0x%08x: REF=0x%08x | NPC=0x%08x" ANSI_NONE "\n",
                   i, pc, ref->gpr[i], sim_cpu.gpr[i]);
            mismatch = true;
        }
    }

    if (sim_cpu.csr_mstatus != ref->csr_mstatus) {
        printf("[DiffTest] mstatus mismatch at PC 0x%08x: NPC=0x%08x REF=0x%08x\n",
               pc, sim_cpu.csr_mstatus, ref->csr_mstatus);
        mismatch = true;
    }
    if (sim_cpu.csr_mtvec != ref->csr_mtvec) {
        printf("[DiffTest] mtvec mismatch at PC 0x%08x: NPC=0x%08x REF=0x%08x\n",
               pc, sim_cpu.csr_mtvec, ref->csr_mtvec);
        mismatch = true;
    }
    if (sim_cpu.csr_mepc != ref->csr_mepc) {
        printf("[DiffTest] mepc mismatch at PC 0x%08x: NPC=0x%08x REF=0x%08x\n",
               pc, sim_cpu.csr_mepc, ref->csr_mepc);
        mismatch = true;
    }
    if (sim_cpu.csr_mcause != ref->csr_mcause) {
        printf("[DiffTest] mcause mismatch at PC 0x%08x: NPC=0x%08x REF=0x%08x\n",
               pc, sim_cpu.csr_mcause, ref->csr_mcause);
        mismatch = true;
    }

    if (mismatch) {
        printf(ANSI_FG_RED "[DiffTest] Error detected! Dumping trace before exit..." ANSI_NONE "\n");
        display_iringbuf();
        fflush(stdout);
        finish_sim(1);
    }
}

void difftest_step() {
    if (!difftest_enabled) return;

    if (diff_skip) {
        diff_context_t ctx = {};
        for (int i = 0; i < 16; i++) {
            ctx.gpr[i] = sim_cpu.gpr[i];
        }
        ctx.pc          = sim_cpu.pc;
        ctx.csr_mstatus = sim_cpu.csr_mstatus;
        ctx.csr_mtvec   = sim_cpu.csr_mtvec;
        ctx.csr_mepc    = sim_cpu.csr_mepc;
        ctx.csr_mcause  = sim_cpu.csr_mcause;

        ref_difftest_regcpy(&ctx, true);
        diff_skip = false;
        return;
    }

    diff_context_t ref_regs = {};
    ref_difftest_exec(1);
    ref_difftest_regcpy(&ref_regs, false);
    checkregs(&ref_regs, sim_cpu.commit_pc);
}
