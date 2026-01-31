#include <verilated.h>
#include "Vtop.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

struct Vtop *top = NULL;
bool is_sdb_running = false;

#define GPR_ARRAY;
#define PC_REG top->pc;

const char *reg_names[] = {
    "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
    "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5"
};

#define YELLOW "\033[1;33m"
#define RESET "\033[0m"

uint32_t sdb_read_reg(int reg_idx){
    if(top == NULL){
        fprintf(stderr, "[Error]: top is NULL\n");
        return 0;
    }
    if(reg_idx < 0 || reg_idx > 31){
        fprintf(stderr, "[Error]: reg_idx out of range\n");
        return 0;
    }    
    return top->rf_debug[reg_idx];
}
uint32_t sdb_read_pc(void){
    if(top == NULL){
        fprintf(stderr, "[Error]: top is NULL\n");
        return 0;
    }
    return top->pc;
}

void sdb_print_reg(void){ 
    if(top == NULL){
        fprintf(stderr, "[Error]: top is NULL\n");
        return;
    }
    printf("Registers Values (RV32E):\n");
    printf("-------------------------\n");
    printf(YELLOW "%-6s" RESET "  %-3s   %-10s   %-10s\n", "Name", "Idx", "Hex Value", "Dec Value");
    printf("-------------------------------------------\n");

    for(int i = 0; i < 16; i++){
        uint32_t value = sdb_read_reg(i);
        printf(YELLOW "%-6s" RESET " x%-2d 0x%08x %-10d\n", reg_names[i], i, value, value);
    }
    printf("-------------------------\n");
}

uint32_t sdb_read_mem(uint32_t addr){
    if top == NULL{
        fprintf(stderr, "[Error]: top is NULL\n");
        return;
    }
    return pmem_read(addr);
}
