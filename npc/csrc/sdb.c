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

uint32_t sdb_read_mem(uint32_t addr, int byte_count ){
    if top == NULL{
        fprintf(stderr, "[Error]: top is NULL\n");
        return 0;
    }
    if (byte_count < 0 || byte_count > 4){
        fprintf(stderr, "[Error]: byte_count out of range\n");
        return 0;
    }
    uint32_t word = pmem_read(addr)

    switch(byte_count){
        case 1:
            return word & 0xff;
        case 2:
            return word & 0xffff;
        case 4:
            return word;
        default:
            fprintf(stderr, "[Error]: byte_count out of range\n");
            return 0;
    }
}

void sdb_scan_mem(uint32_t start_addr, uint32_t num_bytes){
    if(top == NULL){
        fprintf(stderr, "[Error]: top is NULL\n");
        return;
    } 
    if(num_bytes <= 0){
        fprintf(stderr, "[Error]: num_bytes must be greater than 0\n");
        return;
    }

    printf("Scanning Memory (Start Address: 0x%08x, Bytes: %d):\n", start_addr, num_bytes);
    printf("----------------------------------------------------\n");

    uint32_t addr = start_addr;
    int bytes_scanned = 0;

    while (bytes_scanned < num_bytes){
        int bytes_to_scan = (num_bytes - bytes_scanned) > 4 ? 4 : (num_bytes - bytes_scanned);

        uint32_t data = sdb_read_mem(addr, bytes_to_scan);

        printf("0x%08x:", addr);

        for (int i = 0; i < bytes_to_scan; i++){
            uint8_t byte = (data >> (i * 8)) & 0xff;
            printf(" %02x", byte);
            bytes_scanned++;
        }
        for (int i = bytes_to_scan; i < 4; i++){
            printf("   ");
        }
        printf("\n");
        addr += 4;
    }
    printf("----------------------------------------------------\n");
}

void sdb_step(int steps){
    if(top == NULL){
        fprintf(stderr, "[Error]: top is NULL\n");
        return;
    }
    if(steps <= 0){
        fprintf(stderr, "[Error]: steps must be greater than 0\n");
        return;
    }

    for (int i = 0; i < steps; i++){
        top->clk = 0;
        top->eval();
        top->clk = 1;
        top->eval();
        uint32_t curr_pc = sdb_read_pc();
        printf("Step %d: PC = 0x%08x\n", i + 1, curr_pc);
    }
}