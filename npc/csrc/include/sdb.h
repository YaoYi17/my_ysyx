#ifndef __SDB_H__
#define __SDB_H__

#include "common.h"

extern const char *reg_names[16];

// sdb.cpp
void   init_sdb();
int    sdb_mainloop();
word_t sdb_read_reg(int reg_idx);
word_t sdb_read_pc();
void   sdb_print_reg();
void   sdb_scan_mem(paddr_t start_addr, int word_count);

// expr.cpp
void   init_regex();
word_t expr(char *e, bool *success);

// watchpoint.cpp
void init_wp_pool();
void wp_watch(const char *expr_str);
void wp_remove(int no);
void wp_display();
bool check_watchpoints();

#endif