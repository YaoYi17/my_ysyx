#include <stdio.h>
#include <iostream>
#include <verilated.h>
#include "Vtop.h"
#include "verilated_vcd_c.h"
uint32_t pmem_read(uint32_t addr) {
  switch(addr) {
   case 0x0:  return 0x00c00093;  // addi x1, x0, 12  -> 把 12 (0xc) 存入 x1
    case 0x4:  return 0x000080e7;  // jalr x1, x1, 0   -> PC 跳到 x1(12) + 0 = 12
                                   //同时把 PC+4(8) 写回 x1
    case 0x8:  return 0x001000b3;  // add x1, x0, x1   -> (如果不跳，会执行这行)
    case 0xc:  return 0x00508113;  // addi x2, x1, 5   -> (跳到这里) x2 = x1(8) + 5 = 13
    default:   return 0x00000013;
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
