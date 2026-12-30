#include "common.h"
#include "memory.h"
#include "sdb.h"
#include <getopt.h>
#include <string>
#include "perf.h"

#ifndef NPC_SIM
#include <nvboard.h>
void nvboard_bind_all_pins(TopModule *top);
#endif

TopModule  *top                = nullptr;
#ifdef ENABLE_WAVE
VerilatedVcdC *tfp             = nullptr;
#endif
#ifdef ENABLE_CAPSTONE
csh            capstone_handle = 0;
#endif

bool dump_wave      = false;
bool use_nvboard    = false;
bool trace_on       = false;
bool ftrace_enabled = false;
//int  cycles_count   = 0;
//int  main_time      = 0;
uint64_t cycles_count = 0;
uint64_t inst_count  = 0;
uint64_t main_time   = 0;

static bool        is_batch_mode = false;
static const char *diff_so_file  = nullptr;
static const char *pc_trace_file = nullptr;
static const char *mtrace_file   = nullptr;
static const char *btrace_file   = nullptr;

static void reset_npc() {
    top->reset = 1;
    for (int i = 0; i < 20; i++) {
        top->clock = 1; top->eval();
        top->clock = 0; top->eval();
    }

    top->reset = 0;
    top->eval();
    #ifndef NPC_SIM
    for (int i = 0; i < 10; i++) {
        top->clock = 1; top->eval();
        top->clock = 0; top->eval();
    }
    #endif
    //cycles_count++;
}

static void init_all(int argc, char **argv) {
    int opt;
    while ((opt = getopt(argc, argv, "bdfwnt:m:B:")) != -1) {
        switch (opt) {
            case 'b': is_batch_mode  = true;          break;
            case 'd': diff_so_file   = NEMU_SO_PATH;  break;
            case 'f': ftrace_enabled = true;          break;
            case 'w': dump_wave      = true;          break;
            case 'n': use_nvboard    = true;          break;
            case 't': pc_trace_file  = optarg;        break;
            case 'm': mtrace_file    = optarg;        break;
            case 'B': btrace_file    = optarg;        break;
            default:
                fprintf(stderr, "Usage: %s [-b] [-d] [-f] [-w] [-n] [-t trace_file] [img_file]\n", argv[0]);
                exit(1);
        }
    }

    // 1. Capstone 反汇编引擎初始化（可选依赖）
#ifdef ENABLE_CAPSTONE
    if (cs_open(CS_ARCH_RISCV, CS_MODE_RISCV32, &capstone_handle) != CS_ERR_OK) {
        panic("Failed to initialize Capstone");
    }
    cs_option(capstone_handle, CS_OPT_DETAIL, CS_OPT_ON);
#endif

    // 2. 存储区初始化与镜像/ELF 符号加载
    init_mem();
    const char *img_file = (optind < argc) ? argv[optind] : nullptr;
    long img_size = load_img(img_file);

    if (img_file && ftrace_enabled) {
        std::string img_path = img_file;
        size_t dot = img_path.find_last_of('.');
        if (dot != std::string::npos && img_path.substr(dot) == ".bin") {
            std::string elf_path = img_path.substr(0, dot) + ".elf";
            load_symbols(elf_path.c_str());
        }
    }

    // 3. Verilator 模型与波形初始化
    Verilated::commandArgs(argc, argv);
    top = new TopModule;
    
    #ifndef NPC_SIM
    top->externalPins_uart_rx = 1;

    if (use_nvboard){
        nvboard_bind_all_pins(top);
        nvboard_init();
    }
    #endif

#ifdef ENABLE_WAVE
    if (dump_wave) {
        Verilated::traceEverOn(true);
        tfp = new VerilatedVcdC;
        top->trace(tfp, 99);
        tfp->open("waveform.vcd");
    }
#else
    if (dump_wave) {
        fprintf(stderr, "Warning: built without wave trace support, rebuild with WAVE=1 to enable -w.\n");
    }
#endif

    // 4. DiffTest 与调试器初始化
    if (diff_so_file != nullptr) {
        init_difftest(diff_so_file, img_size);
        printf("[NPC] DiffTest enabled using: %s\n", diff_so_file);
    }

    if(pc_trace_file != nullptr){
        perf_trace_open(pc_trace_file);
    }

    if (mtrace_file != nullptr) {
        perf_mtrace_open(mtrace_file);
    }

    if (btrace_file != nullptr) {
        perf_btrace_open(btrace_file);
    }

    reset_npc();
    init_sdb();
}

int main(int argc, char **argv) {
    printf("Hello, ysyx!\n");
    init_all(argc, argv);

    if (is_batch_mode) {
        cpu_exec((uint64_t)-1);
    } else {
        sdb_mainloop();
    }

    cleanup_sim();
    return 0;
}
