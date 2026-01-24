#include <stdio.h>
#include <iostream>
#include <verilated.h>
#include "Vtop.h"
#include "verilated_vcd_c.h"
uint32_t pmem_read(uint32_t addr) {
  if(addr == 0x0)return 0x00500093;
  if(addr == 0x4)return 0x000080e7;
  return 0x00000013;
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
    top->inst = pmem_read(top->pc);

    top->clk = 0; 
    top->eval();
    tfp->dump(main_time++);

    top->clk = 1;
    top->eval();
    tfp->dump(main_time++);

    printf("pc: 0x%x inst: 0x%x pc_src: %d rs1_val: 0x%x\n", top->pc, top->inst, top->pc_src_debug, top->rs1_data_debug); 
  }
  tfp->close();
  delete tfp;
  delete top;
  return 0;
}
