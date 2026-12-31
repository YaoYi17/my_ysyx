/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include <isa.h>
#include <cpu/difftest.h>
#include "../local-include/reg.h"

bool isa_difftest_checkregs(CPU_state *ref_r, vaddr_t pc) {
  bool ok = true;

  for (int i = 0; i < ARRLEN(cpu.gpr); i++){
    if (cpu.gpr[i] != ref_r->gpr[i]){
      printf("gpr[%d] mismatch DUT=0x%08x, REF=0x%08x\n", i, cpu.gpr[i], ref_r->gpr[i]);
      ok = false;
    }
  }

  if(cpu.pc != ref_r->pc){
    printf ("pc mismatch DUT=0x%08x, REF=0x%08x\n", cpu.pc, ref_r->pc);
    ok = false;
  }

  if (cpu.csr.mstatus != ref_r->csr.mstatus ||
      cpu.csr.mtvec   != ref_r->csr.mtvec   ||
      cpu.csr.mepc    != ref_r->csr.mepc    ||
      cpu.csr.mcause  != ref_r->csr.mcause){
    printf("csr mismatch at pc=0x%08x:\n", pc);
    printf("DUT: mstatus=0x%08x mtvec=0x%08x mepc=0x%08x mcause=0x%08x\n", cpu.csr.mstatus, cpu.csr.mtvec, cpu.csr.mepc, cpu.csr.mcause);
    printf("REF: mstatus=0x%08x mtvec=0x%08x mepc=0x%08x mcause=0x%08x\n", ref_r->csr.mstatus, ref_r->csr.mtvec, ref_r->csr.mepc, ref_r->csr.mcause);
    ok = false;
  }
  return ok;
}

void isa_difftest_attach() {
}
