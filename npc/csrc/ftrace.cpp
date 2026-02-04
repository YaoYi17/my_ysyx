#include "common.h"
#include <elf.h>
#include <iterator>

std::vector<Symbol> symbol_table;
int ftrace_depth = 0;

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
    if (fread(shdrs.data(), sizeof(Elf32_Shdr), ehdr.e_shnum, fp) != ehdr.e_shnum) {
        fclose(fp); return; 
    }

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
        if (fread(syms.data(), sizeof(Elf32_Sym), sym_count, fp) != (size_t)sym_count) { /* handle error */ }
        fseek(fp, strtab_sh->sh_offset, SEEK_SET);
        if (fread(strtab.data(), 1, strtab_sh->sh_size, fp) != strtab_sh->sh_size) { /* handle error */ }

        for (int i = 0; i < sym_count; i++) {
            unsigned char type = ELF32_ST_TYPE(syms[i].st_info);
            const char* name_ptr = strtab.data() + syms[i].st_name;

            bool is_valid_func = (name_ptr && strlen(name_ptr) > 0 &&
                     name_ptr[0] != '$' &&            // 过滤 $x, $d 等
                     strcmp(name_ptr, "etext") != 0 && // 过滤段结束符
                     strcmp(name_ptr, "edata") != 0 &&
                     strcmp(name_ptr, "end") != 0);

            // STT_FUNC 表示该符号是一个函数
            if ((type == STT_FUNC || type == STT_NOTYPE) && syms[i].st_value != 0 && is_valid_func) {
                Symbol s;
                s.addr = syms[i].st_value;
                s.size = syms[i].st_size;
                strncpy(s.name, strtab.data() + syms[i].st_name, 127);
                symbol_table.push_back(s);
            }
        }
    }
    fclose(fp);
    printf("\033[1;32m[Ftrace]\033[0m Successfully loaded %zu symbols.\n", symbol_table.size());
}

const char* get_func_name(uint32_t addr) {
    const char* best_match = "???";
    uint32_t min_diff = 0xffffffff;

    for (auto &sym : symbol_table) {
        if (addr >= sym.addr) {
            // 如果有精确的 size 且在范围内，直接返回
            if (sym.size > 0 && addr < sym.addr + sym.size) return sym.name;
            // 如果没有 size，记录离 addr 最近的那个上方标签
            if (addr - sym.addr < min_diff) {
                min_diff = addr - sym.addr;
                best_match = sym.name;
            }
        }
    }
    return best_match;
}

void handle_ftrace(uint32_t pc, uint32_t inst, cs_insn *insn, uint32_t target_addr) {

    bool is_ret = (strcmp(insn->mnemonic, "ret") == 0) || 
                  (inst == 0x00008067) || 
                  (strcmp(insn->mnemonic, "jr") == 0 && (strstr(insn->op_str, "ra") || strstr(insn->op_str, "x1"))); 

//    bool is_jal = (strcmp(insn->mnemonic, "jal") == 0);
//    bool is_jalr = (strcmp(insn->mnemonic, "jalr") == 0)  && !is_ret;
//    bool is_call_pseudo = (strcmp(insn->mnemonic, "call") == 0);

//    bool is_call = is_call_pseudo || 
//                   (is_jal || is_jalr) && (strstr(insn->op_str, "ra") || strstr(insn->op_str, "x1"));

    bool is_call = (strcmp(insn->mnemonic, "jal") == 0 && (strstr(insn->op_str, "ra") || strstr(insn->op_str, "x1"))) ||
                  (strcmp(insn->mnemonic, "jalr") == 0 && (strstr(insn->op_str, "ra") || strstr(insn->op_str, "x1"))) ||
                  (strcmp(insn->mnemonic, "call") == 0);
                  
    if (is_call) {
        const char* func = get_func_name(target_addr);
        printf("\033[1;33m[Ftrace]\033[0m %*s0x%08x: Call [%s@0x%08x]\n", ftrace_depth * 2, "", pc, func, target_addr);
        ftrace_depth++;
    }else if (is_ret) { 
        if(ftrace_depth > 0) ftrace_depth--;
        printf("\033[1;33m[Ftrace]\033[0m %*s0x%08x: Ret  [%s]\n", ftrace_depth * 2, "", pc, get_func_name(pc));
    }
}