#include <verilated.h>
#include "Vtop.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <string.h>
#include "sdb.h"
#include <readline/readline.h>
#include <readline/history.h>

extern  Vtop *top;
bool is_sdb_running = false;
static Vtop *top_module = NULL;

#define GPR_ARRAY
#define PC_REG top->pc

#ifndef ARRLEN
#define ARRLEN(arr) (int)(sizeof(arr) / sizeof(arr[0]))
#endif

extern "C" uint32_t pmem_read(uint32_t raddr);

extern bool is_paused;

const char *reg_names[] = {
    "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
    "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5"
};

#define YELLOW "\033[1;33m"
#define BLUE "\033[1;34m"
#define RESET "\033[0m"

static int is_batch_mode = 0; 

// 命令处理函数声明
static int cmd_help (char *args);
static int cmd_c    (char *args);
static int cmd_q    (char *args);
static int cmd_si   (char *args);
static int cmd_info (char *args);
static int cmd_x    (char *args);
//static int cmd_p    (char *args);
//static int cmd_w    (char *args);
//static int cmd_d    (char *args);

// 命令表
static struct {
    const char *name;
    const char *description;
    int (*handler)(char *);
} cmd_table[] = {
    {"help", "Display information about all supported commands", cmd_help},
    {"c", "Continue the execution of the program", cmd_c},
    {"q", "Exit NPC", cmd_q},
    {"si", "Single step execution", cmd_si},
    {"info", "Print program status", cmd_info},
    {"x", "Scan memory", cmd_x}
    //{"p", "Calculate the expression", cmd_p},
    //{"w", "Set watchpoint", cmd_w},
    //{"d", "Delete watchpoint", cmd_d}
};

#define NR_CMD ARRLEN(cmd_table)

// 获取用户输入的函数
static char *rl_gets() {
    static char *line_read = NULL;
    if (line_read) {
        free(line_read);
        line_read = NULL;
    }
    line_read = readline("(npc) ");
    if (line_read && *line_read) {
        add_history(line_read);
    }
    return line_read;
}

static int cmd_help(char *args) {
    char *arg = strtok(NULL, " ");
    if (arg == NULL) {
        
        for (int i = 0; i < NR_CMD; i++) {
            printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
        }
    } else {
        
        for (int i = 0; i < NR_CMD; i++) {
            if (strcmp(arg, cmd_table[i].name) == 0) {
                printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
                return 0;
            }
        }
        printf("Unknown command '%s'\n", arg);
    }
    return 0;
}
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
    if (top == NULL){
        fprintf(stderr, "[Error]: top is NULL\n");
        return 0;
    }
    if (byte_count < 0 || byte_count > 4){
        fprintf(stderr, "[Error]: byte_count out of range\n");
        return 0;
    }
    uint32_t word = pmem_read(addr);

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

void sdb_scan_mem(uint32_t start_addr, uint32_t num_bytes) {
    if (top == NULL) return;
    if (num_bytes <= 0) return;

    printf("\nMemory dump at " BLUE "0x%08x" RESET " (%d bytes):\n", start_addr, num_bytes);
    printf("------------------------------------------------------------------\n");

    uint32_t addr = start_addr;
    uint32_t end_addr = start_addr + num_bytes;

    while (addr < end_addr) {
        // 1. 打印当前行起始地址
        printf(COLOR_ADDR "0x%08x:  " RESET, addr);

        // 2. 打印十六进制字节（每行固定显示 16 字节，增强对齐感）
        for (int i = 0; i < 16; i++) {
            uint32_t cur_addr = addr + i;
            if (cur_addr < end_addr) {
                // 直接通过 pmem_read 读取包含该字节的整个字
                uint32_t word = pmem_read(cur_addr & ~0x3u);
                // 精确提取该地址对应的字节 (位移取决于地址最后两位)
                uint8_t byte = (word >> ((cur_addr & 0x3u) * 8)) & 0xff;
                
                printf("%02x ", byte);
            } else {
                printf("   "); // 越界补白
            }
            
            // 每 4 字节（一个字）加一个额外的空格，方便看清指令
            if (i % 4 == 3) printf(" ");
        }

        // 3. 打印 ASCII 预览栏（可选，用于看字符串）
        printf(" | ");
        for (int i = 0; i < 16; i++) {
            uint32_t cur_addr = addr + i;
            if (cur_addr < end_addr) {
                uint32_t word = pmem_read(cur_addr & ~0x3u);
                uint8_t c = (word >> ((cur_addr & 0x3u) * 8)) & 0xff;
                printf("%c", (c >= 32 && c <= 126) ? c : '.');
            } else {
                printf(" ");
            }
        }
        printf(" |\n");

        addr += 16; // 换行，地址增加 16
    }
    printf("------------------------------------------------------------------\n");
}

static int cmd_q(char *args) {
    printf("Exiting NPC...\n");
    is_sdb_running = false;
    return -1;
}


static int cmd_c(char *args) {
    printf("Continuing execution...\n");
    is_paused = false;
    return 0;
}

static int cmd_si(char *args){
    int steps = 1;
    if(args != NULL){
        steps = atoi(args);
    }

    for (int i = 0; i < steps; i++){
        top->clk = 0;
        top->eval();
        top->clk = 1;
        top->eval();
        uint32_t curr_pc = sdb_read_pc();
        printf("Step %d: PC = 0x%08x\n", i + 1, curr_pc);
    }
    return 0;
}

static int cmd_info(char *args) {
    if (args == NULL) {
        printf("Usage: info r/w\n");
    } else if (strcmp(args, "r") == 0) {
        sdb_print_reg(); // 打印寄存器
    } 
    //else if (strcmp(arg, "w") == 0) {
    //    wp_display(); // 显示监视点（需实现）
    //}
     else {
        printf("Invalid argument for 'info': '%s'\n", args);
    }
    return 0;
}

static int cmd_x(char *args) {
    if (args == NULL) {
        printf("Usage: x N ADDR\n");
        return 0;
    }

    int num = 0;
    uint32_t addr = 0;
    int parsed = sscanf(args, "%d 0x%x", &num, &addr);
    if (parsed != 2) {
        printf("Usage: x N ADDR\n");
        return 0;
    }

    sdb_scan_mem(addr, num *4); // 每次读取 4 字节
    return 0;
}

void init_sdb(struct Vtop *top){
    top_module = top;
    is_sdb_running = true ; 
}
struct Vtop* get_top_module(void){
    return top_module;
}

int sdb_mainloop() {
    if (is_batch_mode) {
        cmd_c(NULL); // 批量模式下直接运行程序
        return 0;
    }

    for (char *str; (str = rl_gets()) != NULL;) {
        char *str_end = str + strlen(str);

        // 提取命令
        char *cmd = strtok(str, " ");
        if (cmd == NULL) continue;

        // 提取参数
        char *args = cmd + strlen(cmd) + 1;
        if (args >= str_end) {
            args = NULL;
        }

        // 匹配命令并执行
        int i;
        for (i = 0; i < NR_CMD; i++) {
            if (strcmp(cmd, cmd_table[i].name) == 0) {
                int status = cmd_table[i].handler(args);
                if (status < 0) return -1;

                if (strcmp(cmd, "c") == 0) return 0;
                break;
            }
        }

        if (i == NR_CMD) {
            printf("Unknown command '%s'\n", cmd);
        }
    }
    return 0;
}
