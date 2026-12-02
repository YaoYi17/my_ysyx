#ifndef SDB_H
#define SDB_H

#include <stdbool.h>
#include <stdint.h>

struct  VysyxSoCFull;

extern struct VysyxSoCFull *top;
extern bool is_sdb_running;
typedef uint32_t word_t;

void sdb_step(void);
void sdb_print_reg(void);
void sdb_scan_mem(uint32_t start_addr, uint32_t num_bytes);
uint32_t sdb_read_gpr(int reg_idx);
uint32_t sdb_read_pc(void);
uint32_t sdb_read_mem(uint32_t addr, int byte_count);
void init_sdb(struct VysyxSoCFull *top);
int sdb_mainloop();
word_t expr(char *e, bool *success);

#ifdef __cplusplus
extern "C" {
#endif

void cpu_exec(uint64_t n);

#ifdef __cplusplus
}
#endif

void init_wp_pool(void);
void wp_watch(const char *expr_str);
void wp_remove(int no);
void wp_display(void);
bool check_watchpoints(void);

#endif