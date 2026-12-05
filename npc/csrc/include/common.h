#ifndef __COMMON_H__
#define __COMMON_H__

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <capstone/capstone.h>
#include "VysyxSoCFull.h"
#include "verilated_vcd_c.h"


#define panic(format, ...) \
    do { \
        fprintf(stderr, "\033[1;31m[PANIC] " format " at %s:%d\033[0m\n", \
                ##__VA_ARGS__, __FILE__, __LINE__); \
        exit(1); \
    } while (0)
   
// 1. 仿真控制变量
extern VysyxSoCFull *top;
extern VerilatedVcdC* tfp;
extern bool dump_wave;
extern int cycles_count;
extern bool trace_on;
extern bool is_ebreak_hit;
extern csh capstone_handle;
extern int main_time;

struct SimCPUState {
    bool     commit_valid;
    uint32_t pc;
    uint32_t gpr[16];
    uint32_t csr_mstatus, csr_mtvec, csr_mepc, csr_mcause;
};
extern SimCPUState sim_cpu;

// 2. 符号表支持
typedef struct {
    char name[128];
    uint32_t addr;
    uint32_t size;
} Symbol;

extern std::vector<Symbol> symbols;

// 3. 内存与 IO (Memory)
long load_img(const char *img_file);
void init_mem();
void init_time();

void init_flash();

// 4. Trace
void load_symbols(const char *elf_file);
void handle_ftrace(uint32_t pc, uint32_t inst, cs_insn *insn, uint32_t target_addr);
void display_iringbuf();

// 5. Engine

#ifdef __cplusplus
extern "C" {
#endif

void cpu_exec(uint64_t n);

#ifdef __cplusplus
}
#endif

void print_summary();

// 6. Difftest
struct diff_context_t {
  uint32_t gpr[16]; 
  uint32_t pc;
  uint32_t csr_mstatus;
  uint32_t csr_mtvec;
  uint32_t csr_mepc;
  uint32_t csr_mcause;
};

extern void (*ref_difftest_memcpy)(uint32_t addr, void *buf, size_t n, bool direction);
extern void (*ref_difftest_regcpy)(void *dut, bool direction);
extern void (*ref_difftest_exec)(uint64_t n);
extern void (*ref_difftest_init)(int port);
extern bool difftest_enabled;

extern void init_difftest(char *so_file, long img_size, void *img);
extern uint8_t* guest_mem; 
extern long get_img_size();
#endif