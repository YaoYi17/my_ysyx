#include "common.h"
#include <dlfcn.h>
#include <assert.h>

void (*ref_difftest_memcpy)(uint32_t addr, void *buf, size_t n, bool direction) = NULL;
void (*ref_difftest_regcpy)(void *dut, bool direction) = NULL;
void (*ref_difftest_exec)(uint64_t n) = NULL;
void (*ref_difftest_init)(int port) = NULL;
bool difftest_enabled = false;

void init_difftest(char *so_file, long img_size, void *img) { 
    assert(so_file != NULL);

    void *handle = dlopen(so_file, RTLD_LAZY);
    if(!handle){
        fprintf(stderr, "Error loading %s: %s\n", so_file, dlerror());
        assert(0);
    }

    ref_difftest_memcpy = (void (*)(uint32_t, void *, size_t, bool))dlsym(handle, "difftest_memcpy");
    ref_difftest_regcpy = (void (*)(void *, bool))dlsym(handle, "difftest_regcpy");
    ref_difftest_exec = (void (*)(uint64_t))dlsym(handle, "difftest_exec");
    ref_difftest_init = (void (*)(int))dlsym(handle, "difftest_init");

    assert(ref_difftest_memcpy && ref_difftest_regcpy && ref_difftest_exec && ref_difftest_init);

    ref_difftest_init(1234);

    ref_difftest_memcpy(0x80000000, img, img_size, true);

    diff_context_t ctx;
    for (int i = 0; i < 16; i++) {
        ctx.gpr[i] = 0;
    }
    ctx.pc = 0x80000000;
    ctx.csr_mstatus = 0x1800;
    ctx.csr_mtvec   = 0;
    ctx.csr_mepc    = 0;
    ctx.csr_mcause  = 0;

    ref_difftest_regcpy(&ctx, true);
    difftest_enabled = true; 
}