#include "common.h"
#include "sdb.h"
#include <getopt.h>

bool is_batch_mode = false;
bool trace_on = false;
bool is_paused = false;
csh capstone_handle;
VysyxSoCFull *top = nullptr;
VerilatedVcdC* tfp = nullptr;
bool dump_wave = false;
int main_time = 0;
int cycles_count = 0;
int max_cycles = 1000000;
bool ftrace_enabled = false;

char *diff_so_file = NULL;

void init_all(int argc, char **argv){
    int opt;
    
    while((opt = getopt(argc, argv, "bdfw")) != -1){
        switch(opt){
            case 'b':
                is_batch_mode = true;
                break;
            case 'd':
                diff_so_file = (char *)NEMU_SO_PATH;
                break;
            case 'f':
                ftrace_enabled = true;
                break;
            case 'w':
                dump_wave = true;
                break;
            default:
                fprintf(stderr,"Usage: %s [-b][-d][-w] <img_file>\n", argv[0]);
                exit(-1);
        }
    }
    
    // 1. Capstone 初始化
    if(cs_open(CS_ARCH_RISCV, CS_MODE_RISCV32, &capstone_handle) != CS_ERR_OK) {
        panic("Failed to initialize Capstone");
    }
    cs_option(capstone_handle, CS_OPT_DETAIL, CS_OPT_ON);

    // 2. 内存与时间初始化
    init_mem();
    init_time();

    long img_size = 20; 
    if (optind < argc) {
        char *img_file = argv[optind];
        img_size = load_img(img_file);

        // 3. 自动匹配并加载 ELF 符号
        if (ftrace_enabled) {
            std::string img_path = img_file;
            if (img_path.find(".bin") != std::string::npos) {
                std::string elf_path = img_path.substr(0, img_path.find_last_of(".")) + ".elf";
                load_symbols(elf_path.c_str());
            }
        }
    } else {
        printf("[NPC] No image given, using built-in MROM test program.\n");
    }

    // 4. Verilator 初始化
    Verilated::commandArgs(argc, argv);
    top = new VysyxSoCFull;
    if (dump_wave) {
        Verilated::traceEverOn(true);
        tfp = new VerilatedVcdC;
        top->trace(tfp, 99);
        tfp->open("waveform.vcd");
    }
    
    if (diff_so_file != NULL) {
        init_difftest(diff_so_file, img_size, guest_mem);
        printf("[NPC] DiffTest enabled using: %s\n", diff_so_file);
    }

    
}

void reset_npc() {
    top->reset = 1;
    for (int i = 0; i < 20; i++)
    {
        top->clock = 1; top->eval();
        top->clock = 0; top->eval();
    }
    top->reset = 0;
    for (int i = 0; i < 10; i++)
    {
        top->clock = 1; top->eval();
        top->clock = 0; top->eval();
    }
    cycles_count++;
}

int main(int argc,char** argv) {
    printf("Hello, ysyx!\n");

    init_all(argc, argv);

    reset_npc();
    init_sdb(top);
    
    if(is_batch_mode){
        extern void cpu_exec(uint64_t n);
        cpu_exec(-1);
    }else{
        sdb_mainloop();
    }
    
    if(tfp){
        tfp->close();
        delete tfp;
    }

    delete top;
    cs_close(&capstone_handle);
    return 0;
}
