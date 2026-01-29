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
#include <time.h>
#include <errno.h>
#include <sys/time.h>
#include "/home/yao/ysyx-workbench/abstract-machine/am/include/am.h"
#define ARCH_H "arch/riscv.h"

#define RTC_BASE_LOW 0x200BFF8ULL
#define RTC_BASE_HIGH 0x200BFFCULL
#define MEM_SIZE 0x9000000
uint8_t mem[MEM_SIZE];

static uint64_t boot_us = 0;

void init_time(){
    struct timespec ts;
    if (clock_gettime(CLOCK_REALTIME, &ts) != 0){
        printf("[ERROR] clock_gettime failed! errno=%d\n", errno);
        boot_us = 0;
        return;
    }
    boot_us = ts.tv_sec * 1000000ULL + ts.tv_nsec / 1000;
    printf("[INFO] boot time: %llu us\n", boot_us);
}

extern "C" AM_TIMER_UPTIME_T io_read_AM_TIMER_UPTIME() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    uint64_t now_us = (uint64_t)ts.tv_sec * 1000000ULL + ts.tv_nsec / 1000;
    now_us -= boot_us;

    AM_TIMER_UPTIME_T t;
    t.us = now_us;
    // 可加 debug
    printf("[AM-UPTIME] returning %llu us\n", t.us);
    return t;
}
extern "C" AM_TIMER_RTC_T io_read_AM_TIMER_RTC() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    time_t rawtime = ts.tv_sec;
    struct tm *tm_info = gmtime(&rawtime);

    AM_TIMER_RTC_T rtc;
    rtc.year   = tm_info->tm_year + 1900;
    rtc.month  = tm_info->tm_mon + 1;
    rtc.day    = tm_info->tm_mday;
    rtc.hour   = tm_info->tm_hour;
    rtc.minute = tm_info->tm_min;
    rtc.second = tm_info->tm_sec;

    // 可加 debug
    printf("[AM-RTC] %d-%02d-%02d %02d:%02d:%02d\n", rtc.year, rtc.month, rtc.day, rtc.hour, rtc.minute, rtc.second);
    return rtc;
}

// 读取内存的函数，供Verilog模块调用
extern "C" int pmem_read(uint32_t raddr) {
    uint32_t paddr = raddr;
    if (paddr >= 0x10000000 && paddr < 0x10000100) {
        switch (paddr) {
            case 0x10000005:  // Line Status Register (LSR) TX ready
                return 0x60;  // bit5=1 (THRE empty), bit6=1 (TEMT empty) — 更保险，很多驱动看这两个位
            case 0x10000000:  // 数据寄存器读（有些驱动读它清空或检查）
                return 0;     // 或返回 0xff 表示 no data
            default:
                // printf("[UART] read unknown offset 0x%08x\n", paddr);  // debug 用
                return 0;
        }
    }
    /*
    // RTC（统一用 MONOTONIC）
    if (paddr == RTC_BASE_LOW && paddr == RTC_BASE_HIGH || paddr == 0x200BFF8 || paddr == 0x200BFFC) {
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        uint64_t now_us = (uint64_t)ts.tv_sec * 1000000ULL + ts.tv_nsec / 1000;
        now_us -= boot_us;

        static uint32_t last_us = 0;
        printf("[RTC] read 0x%08x, now_us = %llu (delta = %lld us)\n", paddr, now_us, (int64_t)now_us - last_us);
        last_us = now_us;

        if (paddr == RTC_BASE_LOW || paddr == RTC_BASE_HIGH) {
            return (uint32_t)now_us;
        } else {
            return (uint32_t)(now_us >> 32);
        }
        
    }
    */

    uint32_t addr = ((uint32_t)raddr - 0x80000000)  & ~0x3u;
    if (addr < MEM_SIZE) return *(uint32_t *)(mem + addr);
    return 0;
}
    // 写入内存的函数，供Verilog模块调用
extern "C" void pmem_write(int waddr, int wdata, char wmask){
    uint32_t paddr = (uint32_t) waddr;
    if (paddr >= 0x10000000 && paddr < 0x10000100) {
        if (paddr == 0x10000000) {
            if (wmask & 0x1) {
                char ch = (char)(wdata & 0xff);
                putchar(ch);
                fflush(stdout);
                // printf("[UART OUT] %c (0x%02x)\n", ch, (unsigned char)ch);  // debug: 每次输出一个字符都打印
            }
        } else {
            // printf("[UART] ignored write to status/ctrl 0x%08x = 0x%08x\n", paddr, wdata);  // debug
        }
        return;
    }

    uint32_t addr = ((uint32_t)waddr - 0x80000000) & ~0x3u;
    if(addr >= MEM_SIZE)return;
    for(int i = 0; i < 4; i++){
        if ((wmask >> i) & 1) {
        mem[addr + i] = (wdata >> (i * 8)) & 0xFF;
        }
    }
}

bool is_ebreak_hit = false;
extern "C" void set_npc_state(int state){
    is_ebreak_hit = true;
}
/*
void load_hex(const char *hex_file) {
    std::ifstream file(hex_file);
    if (!file) {
        printf("HEX file %s not found!\n", hex_file);
        exit(1);
    }

    std::string line;
    uint32_t total_instructions = 0;

    printf("Loading HEX file: %s\n", hex_file);

    while (std::getline(file, line)) {
        // 忽略标题行
        if (line.find("v3.0 hex words addressed") != std::string::npos) {
            continue;
        }

        // 解析地址:指令行，例如 "00000: 00000413 00052137 00010113 ..."
        std::istringstream iss(line);
        std::string addr_part;
        if (!(iss >> addr_part)) continue; // 获取地址部分

        // 移除冒号
        if (addr_part.back() == ':') {
            addr_part.pop_back();
        }

        uint32_t base_addr = std::stoul(addr_part, nullptr, 16) * 4; // 地址是按字计数的

        std::string inst_hex;
        uint32_t offset = 0;

        while (iss >> inst_hex) {
        // 清理字符串，移除非十六进制字符
        inst_hex.erase(std::remove_if(inst_hex.begin(), inst_hex.end(),[](char c) { return !std::isxdigit(c); }), inst_hex.end());

            if (inst_hex.empty()) continue;

             try {
                uint32_t inst = std::stoul(inst_hex, nullptr, 16);

                uint32_t current_addr = base_addr + offset * 4;

                if (current_addr + 3 >= MEM_SIZE) {
                    printf("Error: Memory overflow at address 0x%08x\n", current_addr);
                    break;
                }
                // 小端序存储
                mem[current_addr]     = inst & 0xFF;
                mem[current_addr + 1] = (inst >> 8) & 0xFF;
                mem[current_addr + 2] = (inst >> 16) & 0xFF;
                mem[current_addr + 3] = (inst >> 24) & 0xFF;

                // 输出前几条指令用于调试
                if (total_instructions < 10) {
                    printf("Loaded instruction at 0x%08x: 0x%08x\n", current_addr, inst);
                }

                offset++;
                total_instructions++;
            } catch (...) {
                printf("Warning: Could not parse hex string: %s\n", inst_hex.c_str());
                continue;
            }
        }
    }

    uint32_t halt_addr = 0x1218;
    uint32_t ebreak_inst = 0x00100073;

    mem[halt_addr]     = ebreak_inst & 0xFF;
    mem[halt_addr + 1] = (ebreak_inst >> 8) & 0xFF;
    mem[halt_addr + 2] = (ebreak_inst >> 16) & 0xFF;
    mem[halt_addr + 3] = (ebreak_inst >> 24) & 0xFF;

    printf("Replaced instruction at 0x%08x with ebreak (0x%08x)\n", halt_addr, ebreak_inst);
    printf("HEX loaded: %s. Total instructions: %d\n", hex_file, total_instructions);
}
*/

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

    size_t ret = fread(mem, 1, size, fp);
    if(ret != (size_t)size){
        printf("Read image error! Expected %ld, got %ld\n", size, ret);
    }

    fclose(fp);
}


int main(int argc,char** argv) {
    printf("Hello, ysyx!\n");
    //load_hex(argv[1]);
    load_img(argv[1]);
    init_time();

    Verilated::commandArgs(argc,argv);

    Vtop *top = new Vtop;
    bool dump_wave = false;
    VerilatedVcdC* tfp = nullptr;

    if (dump_wave) {
    Verilated::traceEverOn(true);
    tfp = new VerilatedVcdC;
    top->trace(tfp,99);
    tfp->open("waveform.vcd");
    }

    int main_time = 0;
    int cycles_count = 0;

    top->rst = 1;
    top->clk = 0; top->eval(); if(dump_wave) tfp->dump(main_time++);
    top->clk = 1; top->eval(); if(dump_wave) tfp->dump(main_time++);
    top->rst = 0;
    cycles_count++;

    int max_cycles = 80000000;

    while (!is_ebreak_hit && !Verilated::gotFinish() && cycles_count < max_cycles) {


    top->clk = 0;
    top->eval();
    if(dump_wave) tfp->dump(main_time++);

    top->clk = 1;
    top->eval();
    if(dump_wave) tfp->dump(main_time++);

    cycles_count++;

    
    if (cycles_count % 10000000 == 0) {
        printf("Running... Cycle %d, Current PC: 0x%08x\n", cycles_count, top->pc);
        }
    
    }
    
    printf("\n========== Simulation Summary ==========\n");

    if (is_ebreak_hit) {
        uint32_t a0_val = top->a0_debug;
        printf("[NPC Info] Hit EBREAK at PC = 0x%08x\n", top->pc);

        if (a0_val == 0) {
            printf("\33[1;32mHIT GOOD TRAP\33[0m (Success!)\n");
        } else {
            printf("\33[1;31mHIT BAD TRAP\33[0m (Fail! Exit code: %d)\n", a0_val);
        }
    }
    else if (cycles_count >= max_cycles) {
        printf("\33[1;33mABORT: Simulation Timeout\33[0m (Max cycles %d reached)\n", max_cycles);
    }
    else if (Verilated::gotFinish()) {
        printf("[NPC Info] Simulation finished by $finish\n");
    }

    printf("Final stats - Cycles: %d, Time steps: %d\n", cycles_count, main_time);
    printf("========================================\n");

    if(dump_wave){
        tfp->close();
        delete tfp;
    }
    delete top;
    return 0;
}
