#include <stdio.h>
#include <iostream>
#include <verilated.h>
#include "Vtop.h"
#include "verilated_vcd_c.h"
#include "svdpi.h"
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <time.h>
#include <errno.h>
#include <sys/time.h>
#include "sdb.h"
#include <capstone/capstone.h>
#include <map>
#include <vector>
#include <elf.h>
#include <cstring>


#define RTC_ADDR_LOW  0xa0000048
#define RTC_ADDR_HIGH 0xa000004c
#define MEM_SIZE 0x9000000
uint8_t mem[MEM_SIZE];

bool trace_on = false;

typedef struct {
    char name[128];
    uint32_t addr;
    uint32_t size;
} Symbol;

std::vector<Symbol> symbol_table;

static uint64_t boot_us = 0;
bool is_paused = false;

csh capstone_handle;

#define MAX_IRINGBUF 16
typedef struct {
    uint32_t pc;
    uint32_t inst;
} ItraceNode;
ItraceNode iringbuf[MAX_IRINGBUF];
int p_iringbuf = 0;

void load_symbols(const char *elf_file) {
    if (elf_file == NULL) {
        printf("[Ftrace] No ELF file provided, skipping symbol load.\n");
        return;
    }

    FILE *fp = fopen(elf_file, "rb");
    if (!fp) {
        printf("[Ftrace] Cannot open ELF file: %s\n", elf_file);
        return;
    }

    Elf32_Ehdr ehdr;
    if (fread(&ehdr, 1, sizeof(Elf32_Ehdr), fp) <= 0) { fclose(fp); return; }

    // 检查 ELF 魔数
    if (memcmp(ehdr.e_ident, ELFMAG, SELFMAG) != 0) {
        printf("[Ftrace] Not a valid ELF file.\n");
        fclose(fp);
        return;
    }

    fseek(fp, ehdr.e_shoff, SEEK_SET);
    std::vector<Elf32_Shdr> shdrs(ehdr.e_shnum);
    fread(shdrs.data(), sizeof(Elf32_Shdr), ehdr.e_shnum, fp);

    Elf32_Shdr *symtab_sh = NULL;
    Elf32_Shdr *strtab_sh = NULL;

    // 遍历 Section Header 找到符号表
    for (int i = 0; i < ehdr.e_shnum; i++) {
        if (shdrs[i].sh_type == SHT_SYMTAB) symtab_sh = &shdrs[i];
        else if (shdrs[i].sh_type == SHT_STRTAB && i != ehdr.e_shstrndx) strtab_sh = &shdrs[i];
    }

    if (symtab_sh && strtab_sh) {
        int sym_count = symtab_sh->sh_size / sizeof(Elf32_Sym);
        std::vector<Elf32_Sym> syms(sym_count);
        std::vector<char> strtab(strtab_sh->sh_size);

        fseek(fp, symtab_sh->sh_offset, SEEK_SET);
        fread(syms.data(), sizeof(Elf32_Sym), sym_count, fp);
        fseek(fp, strtab_sh->sh_offset, SEEK_SET);
        fread(strtab.data(), 1, strtab_sh->sh_size, fp);

        for (int i = 0; i < sym_count; i++) {
            // STT_FUNC 表示该符号是一个函数
            if (ELF32_ST_TYPE(syms[i].st_info) == STT_FUNC && syms[i].st_value != 0) {
                Symbol s;
                s.addr = syms[i].st_value;
                s.size = syms[i].st_size;
                strncpy(s.name, strtab.data() + syms[i].st_name, 127);
                symbol_table.push_back(s);
            }
        }
    }
    fclose(fp);
    printf("[Ftrace] Successfully loaded %zu symbols.\n", symbol_table.size());
}

// 查找函数名
const char* get_func_name(uint32_t addr) {
    for (auto &sym : symbol_table) {
        if (addr >= sym.addr && addr < sym.addr + sym.size) {
            return sym.name;
        }
    }
    return "???";
}
int ftrace_depth = 0;
void handle_ftrace(uint32_t pc, uint32_t inst, cs_insn *insn, uint32_t target_addr) {

    bool is_jal = (strcmp(insn->mnemonic, "jal") == 0);
    bool is_jalr = (strcmp(insn->mnemonic, "jalr") == 0);

    if (is_jal || is_jalr) {
        const char* func = get_func_name(target_addr);
        
        // 判定：只有跳转到函数起始地址时才视为 Call
        if (target_addr != 0 && strcmp(func, "???") != 0) {
            bool is_entry = false;
            for (auto &sym : symbol_table) {
                if (sym.addr == target_addr) { is_entry = true; break; }
            }

            if (is_entry) {
                printf("[Ftrace] %*s0x%08x: Call  [%s@0x%08x]\n", ftrace_depth * 2, "", pc, func, target_addr);
                ftrace_depth++;
            }
        }
    }

    if (inst == 0x00008067) { 
        if(ftrace_depth > 0) ftrace_depth--;
        printf("[Ftrace] %*s0x%08x: Ret  [%s]\n", ftrace_depth * 2, "", pc, get_func_name(pc));
    }
}
extern "C" void trace_inst(int pc, int inst, int next_pc) {
    // 记录到环形缓冲区
    iringbuf[p_iringbuf].pc = (uint32_t)pc;
    iringbuf[p_iringbuf].inst = (uint32_t)inst;
    p_iringbuf = (p_iringbuf + 1) % MAX_IRINGBUF;
    
    if(trace_on){
        cs_insn *insn;
        size_t count = cs_disasm(capstone_handle, (uint8_t *)&inst, 4, (uint32_t)pc, 0, &insn);
        if(count > 0){
            printf("\033[1;36m[Itrace]\033[0m  0x%08x: %08x  %s %s\n", (uint32_t)pc, (uint32_t)inst, insn[0].mnemonic, insn[0].op_str);
            cs_free(insn, count);

            handle_ftrace((uint32_t)pc, (uint32_t)inst, &insn[0], (uint32_t)next_pc);
            
            return;
        }
    }
    uint32_t opcode = inst & 0x7f;
    if(opcode == 0x6f || opcode == 0x67){
        static cs_insn f_insn;
        cs_insn *p_insn = &f_insn;
       if (cs_disasm(capstone_handle, (uint8_t *)&inst, 4, pc, 1, &p_insn) > 0) {
            handle_ftrace(pc, inst, p_insn, next_pc);
        }
    }
}
void display_iringbuf() {
    printf("\n--- Instruction Ring Buffer (Last %d instructions) ---\n", MAX_IRINGBUF);
    cs_insn *insn;
    for (int i = 0; i < MAX_IRINGBUF; i++) {
        int idx = (p_iringbuf + i) % MAX_IRINGBUF;
        if (iringbuf[idx].pc == 0) continue;

        size_t count = cs_disasm(capstone_handle, (uint8_t *)&iringbuf[idx].inst, 4, iringbuf[idx].pc, 0, &insn);
        if (count > 0) {
            printf("%s 0x%08x: %08x  %s %s\n", 
                (i == MAX_IRINGBUF - 1) ? "-->" : "   ", 
                iringbuf[idx].pc, iringbuf[idx].inst, insn[0].mnemonic, insn[0].op_str);
            cs_free(insn, count);
        }
    }
}
extern "C" void trace_mem(bool is_write, int addr, int data, int len) {
    // len 通常对应你 Verilog 里的 mem_type (0:w, 1:h, 2:b)
    const char *type = (len == 0) ? "word" : (len == 1 ? "half" : "byte");
    printf("[Mtrace] %s %s at 0x%08x, data: 0x%08x\n", 
           is_write ? "\033[1;31mWrite\033[0m" : "\033[1;32mRead \033[0m", 
           type, addr, data);
}

void init_time(){
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0){
        printf("[ERROR] clock_gettime failed! errno=%d\n", errno);
        boot_us = 0;
        return;
    }
    boot_us = ts.tv_sec * 1000000ULL + ts.tv_nsec / 1000;
    printf("[INFO] boot time: %lu us\n", (unsigned long)boot_us);
}


// 读取内存的函数，供Verilog模块调用
extern "C" int pmem_read(uint32_t raddr) {
    uint32_t paddr = raddr;
    if (paddr >= 0x10000000 && paddr < 0x10000100) {
        switch (paddr) {
            case 0x10000005:  // Line Status Register (LSR) TX ready
                return 0x60;  // bit5=1 (THRE empty), bit6=1 (TEMT empty) — 更保险，很多驱动看这两个位
            case 0x10000000:  // 数据寄存器读（有些驱动读它清空或检查）
                return 0;     // 或返回 0xff 表示 no data
            default:
                // printf("[UART] read unknown offset 0x%08x\n", paddr);  // debug 用
                return 0;
        }
    }
    
    // RTC（统一用 MONOTONIC）
    if (paddr == RTC_ADDR_LOW || paddr == RTC_ADDR_HIGH) {
        
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        uint64_t now_us = (uint64_t)ts.tv_sec * 1000000ULL + ts.tv_nsec / 1000;
        uint64_t uptime_us = now_us - boot_us;

        //printf("[RTC] paddr: 0x%08x, uptime: %lu us\n", paddr, (unsigned long)uptime_us);

        if (paddr == RTC_ADDR_LOW) {
            return (uint32_t)uptime_us;
        } else {
            return (uint32_t)(uptime_us >> 32);
        }
        
    }
    

    uint32_t addr = ((uint32_t)raddr - 0x80000000)  & ~0x3u;
    if (addr < MEM_SIZE) return *(uint32_t *)(mem + addr);
    return 0;
}
    // 写入内存的函数，供Verilog模块调用
extern "C" void pmem_write(int waddr, int wdata, char wmask){
    uint32_t paddr = (uint32_t) waddr;
    if (paddr >= 0x10000000 && paddr < 0x10000100) {
        if (paddr == 0x10000000) {
            if (wmask & 0x1) {
                char ch = (char)(wdata & 0xff);
                putchar(ch);
                fflush(stdout);
                // printf("[UART OUT] %c (0x%02x)\n", ch, (unsigned char)ch);  // debug: 每次输出一个字符都打印
            }
        } else {
            // printf("[UART] ignored write to status/ctrl 0x%08x = 0x%08x\n", paddr, wdata);  // debug
        }
        return;
    }

    uint32_t addr = ((uint32_t)waddr - 0x80000000) & ~0x3u;
    if(addr >= MEM_SIZE)return;
    for(int i = 0; i < 4; i++){
        if ((wmask >> i) & 1) {
        mem[addr + i] = (wdata >> (i * 8)) & 0xFF;
        }
    }
}

bool is_ebreak_hit = false;
extern "C" void set_npc_state(int state){
    is_ebreak_hit = true;
}
/*
void load_hex(const char *hex_file) {
    std::ifstream file(hex_file);
    if (!file) {
        printf("HEX file %s not found!\n", hex_file);
        exit(1);
    }

    std::string line;
    uint32_t total_instructions = 0;

    printf("Loading HEX file: %s\n", hex_file);

    while (std::getline(file, line)) {
        // 忽略标题行
        if (line.find("v3.0 hex words addressed") != std::string::npos) {
            continue;
        }

        // 解析地址:指令行，例如 "00000: 00000413 00052137 00010113 ..."
        std::istringstream iss(line);
        std::string addr_part;
        if (!(iss >> addr_part)) continue; // 获取地址部分

        // 移除冒号
        if (addr_part.back() == ':') {
            addr_part.pop_back();
        }

        uint32_t base_addr = std::stoul(addr_part, nullptr, 16) * 4; // 地址是按字计数的

        std::string inst_hex;
        uint32_t offset = 0;

        while (iss >> inst_hex) {
        // 清理字符串，移除非十六进制字符
        inst_hex.erase(std::remove_if(inst_hex.begin(), inst_hex.end(),[](char c) { return !std::isxdigit(c); }), inst_hex.end());

            if (inst_hex.empty()) continue;

             try {
                uint32_t inst = std::stoul(inst_hex, nullptr, 16);

                uint32_t current_addr = base_addr + offset * 4;

                if (current_addr + 3 >= MEM_SIZE) {
                    printf("Error: Memory overflow at address 0x%08x\n", current_addr);
                    break;
                }
                // 小端序存储
                mem[current_addr]     = inst & 0xFF;
                mem[current_addr + 1] = (inst >> 8) & 0xFF;
                mem[current_addr + 2] = (inst >> 16) & 0xFF;
                mem[current_addr + 3] = (inst >> 24) & 0xFF;

                // 输出前几条指令用于调试
                if (total_instructions < 10) {
                    printf("Loaded instruction at 0x%08x: 0x%08x\n", current_addr, inst);
                }

                offset++;
                total_instructions++;
            } catch (...) {
                printf("Warning: Could not parse hex string: %s\n", inst_hex.c_str());
                continue;
            }
        }
    }

    uint32_t halt_addr = 0x1218;
    uint32_t ebreak_inst = 0x00100073;

    mem[halt_addr]     = ebreak_inst & 0xFF;
    mem[halt_addr + 1] = (ebreak_inst >> 8) & 0xFF;
    mem[halt_addr + 2] = (ebreak_inst >> 16) & 0xFF;
    mem[halt_addr + 3] = (ebreak_inst >> 24) & 0xFF;

    printf("Replaced instruction at 0x%08x with ebreak (0x%08x)\n", halt_addr, ebreak_inst);
    printf("HEX loaded: %s. Total instructions: %d\n", hex_file, total_instructions);
}
*/

void load_img(const char *img_file) {
    if (img_file == NULL) return;

    FILE *fp = fopen(img_file, "rb");
    if (fp == NULL) {
        printf("Can't open image file: %s\n", img_file);
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    printf("Loading image file: %s, size: %ld bytes\n", img_file, size);

    size_t ret = fread(mem, 1, size, fp);
    if(ret != (size_t)size){
        printf("Read image error! Expected %ld, got %ld\n", size, ret);
    }

    fclose(fp);
}

Vtop *top = nullptr;

VerilatedVcdC* tfp = nullptr;
bool dump_wave = false;
int main_time = 0;
int cycles_count = 0;
//bool is_ebreak_hit = false;
int max_cycles = 1000000;

// --- 执行函数：由 sdb.c 调用 ---
void print_summary() {
    printf("\n========== Simulation Summary ==========\n");
    if (is_ebreak_hit) {
        uint32_t a0_val = top->a0_debug;
        printf("[NPC Info] Hit EBREAK at PC = 0x%08x\n", top->pc);

        if (a0_val == 0) {
            printf("\33[1;32mHIT GOOD TRAP\33[0m (Success!)\n");
        } else {
            printf("\33[1;31mHIT BAD TRAP\33[0m (Fail! Exit code: %d)\n", a0_val);
            display_iringbuf(); // 失败时显示指令序列
        }
    }
    printf("Final stats - Cycles: %d, Time steps: %d\n", cycles_count, main_time);
    printf("========================================\n");
}
extern "C" void cpu_exec(uint64_t n) {
    for (; n > 0; n--) {
        top->clk = 0; top->eval();
        if (dump_wave && tfp) tfp->dump(main_time++);
        
        top->clk = 1; top->eval();
        if (dump_wave && tfp) tfp->dump(main_time++);

        cycles_count++;

        // 检查 ebreak
        if (is_ebreak_hit) {
            print_summary();
            if(dump_wave && tfp) { tfp->close(); }
            cs_close(&capstone_handle);
            exit(0);
            
        }

        // 检查监视点
        if (check_watchpoints()) {
            printf("[NPC] Execution halted due to watchpoint.\n");
            return; // 发现变化，立即返回 sdb_mainloop
        }
    }
}
int main(int argc,char** argv) {
    printf("Hello, ysyx!\n");

    if(cs_open((cs_arch)CS_ARCH_RISCV, CS_MODE_RISCV32, &capstone_handle) != CS_ERR_OK){
        printf("[Error]: Failed to initialize Capstone.\n");
        return -1;
    }
    cs_option(capstone_handle, CS_OPT_DETAIL, CS_OPT_ON);
    //load_hex(argv[1]);
    if(argc < 2){
        printf("Usage: %s <img_file>\n", argv[0]);
        return -1;
    }

    load_img(argv[1]);

    std::string img_path = argv[1];
    std::string elf_path;

    if(img_path.find(".elf") != std::string::npos){
        elf_path = img_path;
    }else{
        size_t last_dot = img_path.find_last_of(".");
        if(last_dot != std::string::npos){
            elf_path = img_path.substr(0, last_dot) + ".elf";
        }
    }

    if(!elf_path.empty()){
        FILE *fp = fopen(elf_path.c_str(), "rb");
        if(fp){
            fclose(fp);
            load_symbols(elf_path.c_str());
        }else{
            printf("[Ftrace] Warning: Failed to open ELF file: %s\n", elf_path.c_str());
        }
    }

    init_time();
    
    Verilated::commandArgs(argc,argv);

    top = new Vtop;


    if (dump_wave) {
        Verilated::traceEverOn(true);
        tfp = new VerilatedVcdC;
        top->trace(tfp,99);
        tfp->open("waveform.vcd");
    }

    top->rst = 1;
    top->clk = 0; top->eval(); if(dump_wave) tfp->dump(main_time++);
    top->clk = 1; top->eval(); if(dump_wave) tfp->dump(main_time++);
    top->rst = 0; top->eval();
    cycles_count++;

    init_sdb(top);
    
    sdb_mainloop();


    /*
    while (!is_ebreak_hit && !Verilated::gotFinish() ) {
        if(is_paused){
            continue;
        }


        top->clk = 0;
        top->eval();
        if(dump_wave) tfp->dump(main_time++);

        top->clk = 1;
        top->eval();
        if(dump_wave) tfp->dump(main_time++);

        cycles_count++;

        if (check_watchpoints()) {
            is_paused = true; 
        }
        //if (cycles_count % 20000000== 0) {
        //    printf("Running... Cycle %d, Current PC: 0x%08x\n", cycles_count, top->pc);
        //    }
    
    }
    */
   /*
    printf("\n========== Simulation Summary ==========\n");

    if (is_ebreak_hit) {
        uint32_t a0_val = top->a0_debug;
        printf("[NPC Info] Hit EBREAK at PC = 0x%08x\n", top->pc);

        if (a0_val == 0) {
            printf("\33[1;32mHIT GOOD TRAP\33[0m (Success!)\n");
        } else {
            printf("\33[1;31mHIT BAD TRAP\33[0m (Fail! Exit code: %d)\n", a0_val);
            display_iringbuf();
        }
    }
    else if (cycles_count >= max_cycles) {
        printf("\33[1;33mABORT: Simulation Timeout\33[0m (Max cycles %d reached)\n", max_cycles);
    }
    else if (Verilated::gotFinish()) {
        printf("[NPC Info] Simulation finished by $finish\n");
    }

    printf("Final stats - Cycles: %d, Time steps: %d\n", cycles_count, main_time);
    printf("========================================\n");
    */
    if(dump_wave){
        tfp->close();
        delete tfp;
    }
    delete top;
    cs_close(&capstone_handle);
    return 0;
}
