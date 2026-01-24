#include <stdio.h>
#include <iostream>
#include <verilated.h>
#include "Vtop.h"
#include "verilated_vcd_c.h"
uint32_t pmem_read(uint32_t addr) {
  switch(addr) {
    case 0x0:  return 0x00500093;  // addi x1, x0, 5     -> x1 = 0 + 5 = 5
    case 0x4:  return 0x00108113;  // addi x1, x1, 10    -> x1 = 5 + 10 = 15
    case 0x8:  return 0x00208193;  // addi x1, x1, -10   -> x1 = 15 + (-10) = 5
    case 0xc:  return 0x001000b3;  // addi x1, x1, 1     -> x1 = 5 + 1 = 6
    case 0x10: return 0x00000013;  // nop (addi x0, x0, 0)
    case 0x14: return 0x00000013;  // nop
    case 0x18: return 0x00000013;  // nop
    case 0x1c: return 0x00000013;  // nop
    default:   return 0x00000013;  // nop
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

  for (int i = 0; i < 10; i++){

    top->clk = 0; 
    top->inst = pmem_read(top->pc);
    top->eval();
    printf("pc: 0x%08x inst: 0x%08x pc_src: %d rs1_val: 0x%x\n", top->pc, top->inst, top->pc_src_debug, top->rs1_data_debug);
    
    tfp->dump(main_time++);

    top->clk = 1;
    top->eval();
    tfp->dump(main_time++);
 
  }
  tfp->close();
  delete tfp;
  delete top;
  return 0;
}
