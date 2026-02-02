#ifndef __COMMON_H__
#define __COMMON_H__

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <capstone/capstone.h>
#include "Vtop.h"
#include "verilated_vcd_c.h"

// 1. 仿真控制变量 (Engine/Main)
extern Vtop *top;
extern VerilatedVcdC* tfp;
extern bool dump_wave;
extern int cycles_count;
extern bool trace_on;
extern bool is_ebreak_hit;
extern csh capstone_handle;

// 2. 内存与 IO (Memory)
void load_img(const char *img_file);
void init_mem();
void init_time();

// 3. 指令追踪与符号 (Trace/Ftrace)
void load_symbols(const char *elf_file);
void handle_ftrace(uint32_t pc, uint32_t inst, cs_insn *insn, uint32_t target_addr);
void display_iringbuf();

// 4. 仿真引擎接口 (Engine)
void cpu_exec(uint64_t n);
void print_summary();

#endif