#ifndef __COMMON_H__
#define __COMMON_H__

#ifdef ENABLE_CAPSTONE
#include <capstone/capstone.h>
#endif
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <inttypes.h>

#ifdef NPC_SIM
#include "Vnpc_sim_top.h"
typedef Vnpc_sim_top TopModule;
#else
#include "VysyxSoCFull.h"
typedef VysyxSoCFull TopModule;
#endif

#ifdef ENABLE_WAVE
#include "verilated_vcd_c.h"
#endif

typedef uint32_t  word_t;
typedef uint32_t  paddr_t;

#ifndef ARRLEN
#define ARRLEN(arr) (int)(sizeof(arr) / sizeof(arr[0]))
#endif

#define ANSI_FG_RED    "\033[1;31m"
#define ANSI_FG_GREEN  "\033[1;32m"
#define ANSI_FG_YELLOW "\033[1;33m"
#define ANSI_FG_CYAN   "\033[1;36m"
#define ANSI_NONE      "\033[0m"

#define panic(format, ...)                                                        \
    do {                                                                          \
        fprintf(stderr, ANSI_FG_RED "[PANIC] " format " at %s:%d" ANSI_NONE "\n", \
                ##__VA_ARGS__, __FILE__, __LINE__);                               \
        exit(1);                                                                  \
    } while (0)
   

// CPU 架构状态快照（由 RTL 通过 DPI 每拍同步）
struct SimCPUState {
    bool     commit_valid;
    uint32_t commit_pc; // 刚提交指令本身的 PC（用于报错/EBREAK 打印）
    uint32_t pc;        // 刚提交指令执行后的下一条 PC（dnpc，用于 DiffTest 与 SDB $pc）
    uint32_t gpr[16];
    uint32_t csr_mstatus;
    uint32_t csr_mtvec;
    uint32_t csr_mepc;
    uint32_t csr_mcause;
};

// 全局仿真实例与控制状态
extern TopModule  *top;
#ifdef ENABLE_WAVE
extern VerilatedVcdC *tfp;
#endif
#ifdef ENABLE_CAPSTONE
extern csh            capstone_handle;
#endif
extern SimCPUState    sim_cpu;

extern bool dump_wave;
extern bool use_nvboard;
extern bool trace_on;
extern bool ftrace_enabled;
extern bool is_ebreak_hit;
//extern int  cycles_count;
//extern int  main_time;
extern uint64_t cycles_count;
extern uint64_t inst_count;
extern uint64_t main_time;

// engine.cpp
void cpu_exec(uint64_t n);
void print_summary();
void cleanup_sim();
[[noreturn]] void finish_sim(int code);

// trace.cpp & ftrace.cpp
void itrace_record(uint32_t pc, uint32_t inst, uint32_t next_pc);
void mtrace_record(bool is_write, uint32_t addr, uint32_t data, int len);
void display_iringbuf();
void load_symbols(const char *elf_file);
void handle_ftrace(uint32_t pc, uint32_t inst, uint32_t target_addr);

// difftest.cpp
void init_difftest(const char *so_file, long img_size);
void difftest_step();
void difftest_skip_ref();

#endif