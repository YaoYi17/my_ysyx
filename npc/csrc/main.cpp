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
extern "C" int pmem_read(uint32_t raddr) {
  uint32_t addr = (uint32_t)raddr &~0x3u;
  if (addr < MEM_SIZE) return *(uint32_t *)(mem + addr);
  return 0;
}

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
    if (is_ebreak_hit) {

        uint32_t a0_val = top->rootp->top__DOT__my_rf__DOT__rf[10];
        printf("\n[NPC Info] Hit ebreak at PC = 0x%08x\n", top->pc);
        printf("[Result] a0 (x10) = %d (hex: 0x%08x)\n", a0_val, a0_val);
        if (a0_val == 0x37) { // 假设 sum(1..10)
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
