#include <stdio.h>
#include <iostream>
#include <verilated.h>
#include "Vtop.h"
#include "verilated_vcd_c.h"
#include "svdpi.h"
uint32_t pmem_read(uint32_t addr) {
  switch(addr) {
    case 0x00: return 0x01400513; // addi a0, x0, 20
    case 0x04: return 0x010000e7; // jalr ra, x0, 16 (跳到 0x10)
      
        // 修改这里：让它跳转到 0x0c 而不是 0x04
    case 0x08: return 0x00c00067; // jalr x0, x0, 12 (target = 0 + 12 = 0x0c)
        
    case 0x0c: return 0x00100073; // ebreak (停机)

    case 0x10: return 0x00a50513; // addi a0, a0, 10
    case 0x14: return 0x00008067; // jalr x0, ra, 0  (跳回 ra，即 0x08)
    default:   return 0x00000013; // nop
  }
}
bool is_ebreak_hit = false;

extern "C" void set_npc_state(int state){
  if(state == 0){
    is_ebreak_hit = true;
  }
}
int main(int argc,char** argv) {
  printf("Hello, ysyx!\n");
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
    top->inst = pmem_read(top->pc);
    top->eval();
    printf("pc: 0x%08x inst: 0x%08x pc_src: %d rs1_val: 0x%x\n", top->pc, top->inst, top->pc_src_debug, top->rs1_data_debug);
    
    tfp->dump(main_time++);

    top->clk = 1;
    top->eval();
    tfp->dump(main_time++);
    if (is_ebreak_hit) {
        printf("\n[NPC Info] Hit ebreak at PC = 0x%08x\n", top->pc);
        break;
    }
  }
  tfp->close();
  delete tfp;
  delete top;
  return 0;
}
