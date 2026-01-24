#include <stdio.h>
#include <iostream>
#include <verilated.h>
#include "Vtop.h"

unint32_t pmem_read(uint32_t addr) {
  if(addr == 0x0)return 0x00a00093;
  if(addr == 0x4)return 0x00508113;
  return 0x00000013;
}
int main(int argc,char** argv) {
  printf("Hello, ysyx!\n");
  Verilated::commandArgs(argc,argv);
  Vtop *top = new Vtop;

  top->rst = 1; top->clk = 0; top->eval();
  top->clk = 1; top->eval();
  top->rst = 0; top->eval();

  for (int i = 0; i < 5; i++){
    top->inst = pmem_read(top->pc);
    top->clk = 0; top->eval();
    top->rst = 1; top->eval();

    printf("pc: 0x%x inst: 0x%x\n", top->pc, top->inst);
  }
  delete top;
  return 0;
}
