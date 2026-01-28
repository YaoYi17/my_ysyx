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

#define MEM_SIZE 0x900000
uint8_t mem[MEM_SIZE + 16];

// 读取内存的函数，供Verilog模块调用
extern "C" int pmem_read(uint32_t raddr) {
    if(raddr < 0x80000000 ) return 0;

    uint32_t offset = ((uint32_t)raddr - 0x80000000) &~0x3u;
    if (offset + 4 > MEM_SIZE) return 0;
    return *(uint32_t *)(mem + offset);
}

// 写入内存的函数，供Verilog模块调用
extern "C" void pmem_write(int waddr, int wdata, char wmask){
    uint32_t addr = (uint32_t)waddr;

    if((uint32_t)waddr == 0x10000000){
        putchar((char)(wdata & 0xFF));
        fflush(stdout);
        return;
    }

    if(waddr < 0x80000000 || waddr >= 0x90000000)return;

    if (addr < 0x80000000 || addr >= 0x80000000 + MEM_SIZE) {
        printf("Warning: Illegal write access at 0x%08x\n", addr);
        return; 
    }  

    uint32_t offset = ((uint32_t)waddr - 0x80000000) &~0x3u;
    if(offset >= MEM_SIZE)return;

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
/** 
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
            inst_hex.erase(std::remove_if(inst_hex.begin(), inst_hex.end(),
                         [](char c) { return !std::isxdigit(c); }), inst_hex.end());
            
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
      
    uint32_t halt_addr = 0x224;
    uint32_t ebreak_inst = 0x00100073;

    mem[halt_addr]     = ebreak_inst & 0xFF;
    mem[halt_addr + 1] = (ebreak_inst >> 8) & 0xFF;
    mem[halt_addr + 2] = (ebreak_inst >> 16) & 0xFF;
    mem[halt_addr + 3] = (ebreak_inst >> 24) & 0xFF;

    printf("Replaced instruction at 0x%08x with ebreak (0x%08x)\n", halt_addr, ebreak_inst); 
    printf("HEX loaded: %s. Total instructions: %d\n", hex_file, total_instructions);
} 
**/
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
  //top->clk = 0; top->eval(); if(dump_wave) tfp->dump(main_time++);
  top->rst = 0; 
  cycles_count++;

  int max_cycles = 80000000;

  while (!is_ebreak_hit && !Verilated::gotFinish() && cycles_count < max_cycles) {

    // --- 时钟下沿 (Falling Edge) ---
    top->clk = 0; 
    top->eval();
    if(dump_wave) tfp->dump(main_time++);

    if (cycles_count < 15) {
        printf("Cycle %d: PC = 0x%08x, Inst = 0x%08x, rst = %d\n", 
            cycles_count, top->pc, pmem_read(top->pc), top->rst);
    }

    // --- 时钟上沿 (Rising Edge) ---
    top->clk = 1;
    top->eval();
    if(dump_wave) tfp->dump(main_time++);

    cycles_count++;

    // 每 10000 个周期打印一次进度，防止仿真看起来像卡死了
    if (cycles_count % 10000000 == 0) {
        printf("Running... Cycle %d, Current PC: 0x%08x\n", cycles_count, top->pc);
    }
  }

  // --- 仿真结束判定 ---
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

  // --- 资源清理 ---
  if(dump_wave){
    tfp->close();
    delete tfp;
  }
  delete top;
  return 0;
}

