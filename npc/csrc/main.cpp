#include <stdio.h>
#include <iostream>
#include <verilated.h>
#include "Vtop.h"
#include "verilated_vcd_c.h"
#include "svdpi.h"
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>

// 内存大小定义为 16MB，确保空间充裕
#define MEM_SIZE 0x1000000 
uint8_t mem[MEM_SIZE + 16];

// --- 内存读取函数 (DPI-C) ---
extern "C" int pmem_read(uint32_t raddr) {
    if (raddr < 0x80000000 || raddr >= 0x80000000 + MEM_SIZE) return 0;

    uint32_t offset = (raddr - 0x80000000) & ~0x3u;
    return *(uint32_t *)(mem + offset);
}

// --- 内存写入函数 (DPI-C) ---
extern "C" void pmem_write(int waddr, int wdata, char wmask) {
    uint32_t addr = (uint32_t)waddr;

    // 1. 串口输出逻辑 (针对 AM 的 putch)
    if (addr == 0x10000000) {
        putchar((char)(wdata & 0xFF));
        fflush(stdout);
        return;
    }

    // 2. 内存范围保护
    if (addr < 0x80000000 || addr >= 0x80000000 + MEM_SIZE) {
        // 如果访问了非法地址，可以直接返回，防止 C++ 崩溃
        return; 
    }

    // 3. 计算数组偏移量 (核心修复点)
    uint32_t offset = addr - 0x80000000;

    // 4. 按字节掩码写入
    for (int i = 0; i < 4; i++) {
        if ((wmask >> i) & 1) {
            if (offset + i < MEM_SIZE) {
                mem[offset + i] = (wdata >> (i * 8)) & 0xFF;
            }
        }
    }
}

// --- 状态控制 ---
bool is_ebreak_hit = false;
extern "C" void set_npc_state(int state) {
    is_ebreak_hit = true;
}

// --- 镜像加载 ---
void load_img(const char *img_file) {
    if (img_file == NULL) return;

    FILE *fp = fopen(img_file, "rb");
    if (fp == NULL) {
        printf("Can't open image file: %s\n", img_file);
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    printf("Loading image file: %s, size: %ld bytes\n", img_file, size);

    if (size > MEM_SIZE) {
        printf("Error: Image size %ld exceeds MEM_SIZE %d\n", size, MEM_SIZE);
        exit(1);
    }

    size_t ret = fread(mem, 1, size, fp);
    if (ret != (size_t)size) {
        printf("Read image error! Expected %ld, got %ld\n", size, ret);
    }

    fclose(fp);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <img_file>\n", argv[0]);
        return 1;
    }

    printf("Hello, ysyx! Simulation Start.\n");
    load_img(argv[1]);

    Verilated::commandArgs(argc, argv);
    Vtop *top = new Vtop;

    // 波形开关
    bool dump_wave = false; 
    VerilatedVcdC* tfp = nullptr;
    if (dump_wave) {
        Verilated::traceEverOn(true);
        tfp = new VerilatedVcdC;
        top->trace(tfp, 99);
        tfp->open("waveform.vcd");
    }

    int main_time = 0;
    int cycles_count = 0;

    // --- 稳妥的复位序列 ---
    top->rst = 1;
    top->clk = 0; top->eval(); if(dump_wave) tfp->dump(main_time++);
    top->clk = 1; top->eval(); if(dump_wave) tfp->dump(main_time++);
    top->rst = 0; 
    top->clk = 0; top->eval(); if(dump_wave) tfp->dump(main_time++);

    int max_cycles = 80000000;

    // --- 主仿真循环 ---
    while (!is_ebreak_hit && !Verilated::gotFinish() && cycles_count < max_cycles) {
        
        // 打印调试信息（前 20 个周期）
        if (cycles_count < 20) {
            printf("Cycle %d: PC = 0x%08x, Inst = 0x%08x, rst = %d\n", 
                   cycles_count, top->pc, pmem_read(top->pc), top->rst);
        }

        // 时钟上升沿
        top->clk = 1;
        top->eval();
        if(dump_wave) tfp->dump(main_time++);

        // 时钟下降沿
        top->clk = 0;
        top->eval();
        if(dump_wave) tfp->dump(main_time++);

        cycles_count++;

        if (cycles_count % 10000000 == 0) {
            printf("Running... Cycle %d, Current PC: 0x%08x\n", cycles_count, top->pc);
        }
    }

    // --- 仿真结果总结 ---
    printf("\n========== Simulation Summary ==========\n");
    if (is_ebreak_hit) {
        // 假设你在 top.v 中定义了 a0 的 DPI 导出或信号
        uint32_t a0_val = top->rootp->top__DOT__u_regfile__DOT__rf[10]; // 示例：直接访问寄存器堆，需根据实际层级修改
        printf("[NPC Info] Hit EBREAK at PC = 0x%08x\n", top->pc);
        
        if (a0_val == 0) {
            printf("\33[1;32mHIT GOOD TRAP\33[0m (Success!)\n");
        } else {
            printf("\33[1;31mHIT BAD TRAP\33[0m (Fail! Exit code: %d)\n", a0_val);
        }
    } 
    else if (cycles_count >= max_cycles) {
        printf("\33[1;33mABORT: Simulation Timeout\33[0m\n");
    }

    printf("Final stats - Cycles: %d\n", cycles_count);
    printf("========================================\n");

    if(dump_wave){
        tfp->close();
        delete tfp;
    }
    delete top;
    return 0;
}
