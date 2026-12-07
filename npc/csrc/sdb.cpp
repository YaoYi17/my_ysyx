#include "sdb.h"
#include "memory.h"
#include <readline/history.h>
#include <readline/readline.h>
#include <stdlib.h>
#include <string.h>

const char *reg_names[16] = {
    "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
    "s0",   "s1", "a0", "a1", "a2", "a3", "a4", "a5"
};

static int cmd_help(char *args);
static int cmd_c   (char *args);
static int cmd_q   (char *args);
static int cmd_si  (char *args);
static int cmd_info(char *args);
static int cmd_x   (char *args);
static int cmd_p   (char *args);
static int cmd_w   (char *args);
static int cmd_d   (char *args);

static struct {
    const char *name;
    const char *description;
    int (*handler)(char *);
} cmd_table[] = {
    {"help", "Display information about all supported commands", cmd_help},
    {"c",    "Continue the execution of the program",            cmd_c   },
    {"q",    "Exit NPC",                                         cmd_q   },
    {"si",   "Single step execution: si [N]",                    cmd_si  },
    {"info", "Print program status: info r | info w",            cmd_info},
    {"x",    "Scan memory: x N EXPR",                            cmd_x   },
    {"p",    "Evaluate expression: p EXPR",                      cmd_p   },
    {"w",    "Set watchpoint: w EXPR",                           cmd_w   },
    {"d",    "Delete watchpoint: d N",                           cmd_d   },
};

#define NR_CMD ARRLEN(cmd_table)

static char *rl_gets() {
    static char *line_read = nullptr;
    if (line_read) {
        free(line_read);
        line_read = nullptr;
    }
    line_read = readline("(npc) ");
    if (line_read && *line_read) {
        add_history(line_read);
    }
    return line_read;
}

word_t sdb_read_reg(int reg_idx) {
    if (reg_idx < 0 || reg_idx >= 16) {
        fprintf(stderr, "[SDB] reg_idx %d out of range (0..15)\n", reg_idx);
        return 0;
    }
    return sim_cpu.gpr[reg_idx];
}

word_t sdb_read_pc() {
    return sim_cpu.pc;
}

void sdb_print_reg() {
    printf("Registers Values (RV32E):\n");
    printf("-------------------------------------------\n");
    printf(ANSI_FG_YELLOW "%-6s" ANSI_NONE " %-4s %-12s %-10s\n",
           "Name", "Idx", "Hex Value", "Dec Value");
    printf("-------------------------------------------\n");
    for (int i = 0; i < 16; i++) {
        word_t val = sdb_read_reg(i);
        printf(ANSI_FG_YELLOW "%-6s" ANSI_NONE " x%-3d 0x%08x   %-10u\n",
               reg_names[i], i, val, val);
    }
    printf(ANSI_FG_YELLOW "%-6s" ANSI_NONE "      0x%08x\n", "pc", sim_cpu.pc);
    printf("-------------------------------------------\n");
}

void sdb_scan_mem(paddr_t start_addr, int word_count) {
    if (word_count <= 0) {
        printf("Usage: x N EXPR (N must be > 0)\n");
        return;
    }

    printf("Scanning Memory (Start: 0x%08x, Words: %d):\n", start_addr, word_count);
    printf("----------------------------------------------------\n");
    for (int i = 0; i < word_count; i++) {
        paddr_t addr = start_addr + (paddr_t)(i * 4);
        word_t  data = paddr_read(addr, 4);
        printf("0x%08x:  0x%08x  (%02x %02x %02x %02x)\n",
               addr, data,
               data & 0xff, (data >> 8) & 0xff,
               (data >> 16) & 0xff, (data >> 24) & 0xff);
    }
    printf("----------------------------------------------------\n");
}

static int cmd_help(char *args) {
    char *arg = strtok(args, " ");
    if (arg == nullptr) {
        for (int i = 0; i < NR_CMD; i++) {
            printf("%-6s - %s\n", cmd_table[i].name, cmd_table[i].description);
        }
    } else {
        for (int i = 0; i < NR_CMD; i++) {
            if (strcmp(arg, cmd_table[i].name) == 0) {
                printf("%-6s - %s\n", cmd_table[i].name, cmd_table[i].description);
                return 0;
            }
        }
        printf("Unknown command '%s'\n", arg);
    }
    return 0;
}

static int cmd_c(char *args) {
    (void)args;
    trace_on = false;
    cpu_exec((uint64_t)-1);
    return 0;
}

static int cmd_q(char *args) {
    (void)args;
    printf("Exiting NPC...\n");
    return -1;
}

static int cmd_si(char *args) {
    int steps = (args != nullptr) ? atoi(args) : 1;
    if (steps <= 0) steps = 1;
    trace_on = true;
    cpu_exec((uint64_t)steps);
    return 0;
}

static int cmd_info(char *args) {
    char *sub = strtok(args, " ");
    if (sub == nullptr) {
        printf("Usage: info r | info w\n");
    } else if (strcmp(sub, "r") == 0) {
        sdb_print_reg();
    } else if (strcmp(sub, "w") == 0) {
        wp_display();
    } else {
        printf("Invalid argument for 'info': '%s'\n", sub);
    }
    return 0;
}

static int cmd_x(char *args) {
    if (args == nullptr) {
        printf("Usage: x N EXPR\n");
        return 0;
    }
    char *n_str    = strtok(args, " ");
    char *expr_str = strtok(nullptr, "");
    if (n_str == nullptr || expr_str == nullptr) {
        printf("Usage: x N EXPR\n");
        return 0;
    }

    int  num     = atoi(n_str);
    bool success = false;
    paddr_t addr = expr(expr_str, &success);
    if (!success) {
        printf("Invalid address expression: '%s'\n", expr_str);
        return 0;
    }

    sdb_scan_mem(addr, num);
    return 0;
}

static int cmd_p(char *args) {
    if (args == nullptr) {
        printf("Usage: p EXPR\n");
        return 0;
    }
    bool   success = false;
    word_t res     = expr(args, &success);
    if (!success) {
        puts("Invalid expression");
    } else {
        printf("0x%08x (%u)\n", res, res);
    }
    return 0;
}

static int cmd_w(char *args) {
    if (args == nullptr) {
        printf("Usage: w EXPR\n");
        return 0;
    }
    wp_watch(args);
    return 0;
}

static int cmd_d(char *args) {
    if (args == nullptr) {
        printf("Usage: d N\n");
        return 0;
    }
    wp_remove(atoi(args));
    return 0;
}

void init_sdb() {
    init_regex();
    init_wp_pool();
}

int sdb_mainloop() {
    for (char *str; (str = rl_gets()) != nullptr;) {
        char *str_end = str + strlen(str);

        char *cmd = strtok(str, " ");
        if (cmd == nullptr) continue;

        char *args = cmd + strlen(cmd) + 1;
        if (args >= str_end) {
            args = nullptr;
        }

        int i;
        for (i = 0; i < NR_CMD; i++) {
            if (strcmp(cmd, cmd_table[i].name) == 0) {
                if (cmd_table[i].handler(args) < 0) return 0;
                break;
            }
        }
        if (i == NR_CMD) {
            printf("Unknown command '%s'\n", cmd);
        }
    }
    return 0;
}
