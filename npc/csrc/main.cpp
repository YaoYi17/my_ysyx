#include <stdio.h>
#include <iostream>
#include <verilated.h>
#include "Vtop.h"
#include "verilated_vcd_c.h"
#include "svdpi.h"
#include <fstream>
#include <string>

#define MEM_SIZE 0x10000
uint8_t mem[MEM_SIZE];

// 读取内存的函数，供Verilog模块调用
extern "C" int pmem_read(uint32_t raddr) {
  uint32_t addr = (uint32_t)raddr &~0x3u;
  if (addr < MEM_SIZE) return *(uint32_t *)(mem + addr);
  return 0;
}

// 写入内存的函数，供Verilog模块调用
extern "C" void pmem_write(int waddr, int wdata, char wmask){
  uint32_t addr = (uint32_t)waddr &~0x3u;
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

void load_hex(const char *hex_file) {
    std::ifstream file(hex_file);
    if (!file) {
        printf("HEX file %s not found!\n", hex_file);
        exit(1);
    }

    std::string line;
    uint32_t addr = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        try {
 
            uint32_t inst = std::stoul(line, nullptr, 16);
            
        
            mem[addr]     = inst & 0xFF;
            mem[addr + 1] = (inst >> 8) & 0xFF;
            mem[addr + 2] = (inst >> 16) & 0xFF;
            mem[addr + 3] = (inst >> 24) & 0xFF;
            addr += 4;
        } catch (...) {
            continue;
        }
    } 
    uint32_t ebreak_inst = 0x00100073;
    mem[addr]     = ebreak_inst & 0xFF;
    mem[addr + 1] = (ebreak_inst >> 8) & 0xFF;
    mem[addr + 2] = (ebreak_inst >> 16) & 0xFF;
    mem[addr + 3] = (ebreak_inst >> 24) & 0xFF;

    printf("HEX loaded: %s. Program size: %d bytes. ebreak injected at 0x%x\n", hex_file, addr, addr);
} 
int main(int argc,char** argv) {
  printf("Hello, ysyx!\n");
  load_hex(argv[1]);

  uint32_t halt_addr = 0x224; 
  uint32_t ebreak_code = 0x00100073;

  if (halt_addr < MEM_SIZE) {
        mem[halt_addr]     = ebreak_code & 0xFF;
        mem[halt_addr + 1] = (ebreak_code >> 8) & 0xFF;
        mem[halt_addr + 2] = (ebreak_code >> 16) & 0xFF;
        mem[halt_addr + 3] = (ebreak_code >> 24) & 0xFF;
        printf("[NPC] Patched ebreak at halt address: 0x%08x\n", halt_addr);
    }

  Verilated::commandArgs(argc,argv);
  Verilated::traceEverOn(true);
  Vtop *top = new Vtop;
  VerilatedVcdC* tfp = new VerilatedVcdC;

  top->trace(tfp,99);
  tfp->open("waveform.vcd");

  int main_time = 0;

  top->rst = 1; 
  top->clk = 0; top->eval(); tfp->dump(main_time++);
  top->clk = 1; top->eval(); tfp->dump(main_time++);
  top->rst = 0; 

  while (!is_ebreak_hit && !Verilated::gotFinish()) {

    top->clk = 0; 
  
    top->eval();
    printf("pc: 0x%08x inst: 0x%08x pc_src: %d rs1_val: 0x%x\n", top->pc, pmem_read(top->pc), top->pc_src_debug, top->rs1_data_debug);
    
    tfp->dump(main_time++);

    top->clk = 1;
    top->eval();
    tfp->dump(main_time++);
    printf("pc: 0x%08x inst: 0x%08x pc_src: %d rs1_val: 0x%x a0: %d\n", top->pc, pmem_read(top->pc), top->pc_src_debug, top->rs1_data_debug,top->a0_debug);
    if (is_ebreak_hit) {

        int a0_val = top->a0_debug;
        printf("\n[NPC Info] Hit ebreak at PC = 0x%08x\n", top->pc);
        printf("[Result] a0 (x10) = %d (hex: 0x%08x)\n", a0_val, a0_val);
        if (a0_val == 32'd0) { 
        printf("Verification PASSED!\n");
    } else {
        printf("Verification FAILED!\n");
    }
        break;
    }
  }
  tfp->close();
  delete tfp;
  delete top;
  return 0;
}
