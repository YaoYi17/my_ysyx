#ifndef SDB_H
#define SDB_H

#include <stdbool.h>
#include <stdint.h>

struct  Vtop;

extern struct Vtop *top;
extern bool is_sdb_running;

void sdb_mainloop(void);
void sdb_step(void);
void sdb_print_reg(void);
void sdb_scan_mem(void);
uint32_t sdb_read_gpr(int reg_idx);
uint32_t sdb_read_pc(void);
void sdb_read_mem(void);


#endif