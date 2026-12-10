#include "common.h"
#include <elf.h>
#include <string.h>
#include <vector>

struct Symbol {
    char     name[128];
    uint32_t addr;
    uint32_t size;
};

static std::vector<Symbol> symbol_table;
static int                 ftrace_depth = 0;

void load_symbols(const char *elf_file) {
    if (elf_file == nullptr) {
        printf("[Ftrace] No ELF file provided, skipping symbol load.\n");
        return;
    }

    FILE *fp = fopen(elf_file, "rb");
    if (!fp) {
        printf("[Ftrace] Cannot open ELF file: %s\n", elf_file);
        return;
    }

    Elf32_Ehdr ehdr;
    if (fread(&ehdr, 1, sizeof(Elf32_Ehdr), fp) != sizeof(Elf32_Ehdr)) {
        fclose(fp);
        return;
    }

    if (memcmp(ehdr.e_ident, ELFMAG, SELFMAG) != 0) {
        printf("[Ftrace] Not a valid ELF file: %s\n", elf_file);
        fclose(fp);
        return;
    }

    fseek(fp, ehdr.e_shoff, SEEK_SET);
    std::vector<Elf32_Shdr> shdrs(ehdr.e_shnum);
    if (fread(shdrs.data(), sizeof(Elf32_Shdr), ehdr.e_shnum, fp) != ehdr.e_shnum) {
        fclose(fp);
        return;
    }

    Elf32_Shdr *symtab_sh = nullptr;
    Elf32_Shdr *strtab_sh = nullptr;
    for (int i = 0; i < ehdr.e_shnum; i++) {
        if (shdrs[i].sh_type == SHT_SYMTAB) {
            symtab_sh = &shdrs[i];
        } else if (shdrs[i].sh_type == SHT_STRTAB && i != ehdr.e_shstrndx) {
            strtab_sh = &shdrs[i];
        }
    }

    if (symtab_sh && strtab_sh) {
        size_t sym_count = symtab_sh->sh_size / sizeof(Elf32_Sym);
        std::vector<Elf32_Sym> syms(sym_count);
        std::vector<char>      strtab(strtab_sh->sh_size);

        fseek(fp, symtab_sh->sh_offset, SEEK_SET);
        if (fread(syms.data(), sizeof(Elf32_Sym), sym_count, fp) != sym_count) {
            fclose(fp);
            return;
        }
        fseek(fp, strtab_sh->sh_offset, SEEK_SET);
        if (fread(strtab.data(), 1, strtab_sh->sh_size, fp) != strtab_sh->sh_size) {
            fclose(fp);
            return;
        }

        for (size_t i = 0; i < sym_count; i++) {
            if (syms[i].st_name >= strtab.size()) continue;

            unsigned char type     = ELF32_ST_TYPE(syms[i].st_info);
            const char   *name_ptr = strtab.data() + syms[i].st_name;

            bool is_valid_func = (name_ptr[0] != '\0' &&
                                  name_ptr[0] != '$' &&
                                  strcmp(name_ptr, "etext") != 0 &&
                                  strcmp(name_ptr, "edata") != 0 &&
                                  strcmp(name_ptr, "end") != 0);

            if ((type == STT_FUNC || type == STT_NOTYPE) && syms[i].st_value != 0 && is_valid_func) {
                Symbol s = {};
                s.addr   = syms[i].st_value;
                s.size   = syms[i].st_size;
                strncpy(s.name, name_ptr, sizeof(s.name) - 1);
                s.name[sizeof(s.name) - 1] = '\0';
                symbol_table.push_back(s);
            }
        }
    }

    fclose(fp);
    printf(ANSI_FG_GREEN "[Ftrace]" ANSI_NONE " Loaded %zu symbols from %s.\n",
           symbol_table.size(), elf_file);
}

static const char *get_func_name(uint32_t addr) {
    int      best_idx     = -1;
    uint32_t closest_addr = 0;

    for (size_t i = 0; i < symbol_table.size(); i++) {
        if (addr >= symbol_table[i].addr) {
            if (best_idx == -1 || symbol_table[i].addr > closest_addr) {
                closest_addr = symbol_table[i].addr;
                best_idx     = (int)i;
            }
        }
    }

    if (best_idx != -1 && (addr - closest_addr < 0x1000)) {
        return symbol_table[best_idx].name;
    }
    return "???";
}

void handle_ftrace(uint32_t pc, uint32_t inst, cs_insn *insn, uint32_t target_addr) {
    uint32_t rd     = (inst >> 7) & 0x1f;
    uint32_t rs1    = (inst >> 15) & 0x1f;
    uint32_t opcode = inst & 0x7f;

    bool is_call = ((strcmp(insn->mnemonic, "jal") == 0 || strcmp(insn->mnemonic, "jalr") == 0) && rd == 1);
    bool is_ret  = (opcode == 0x67 && rd == 0 && rs1 == 1);

    if (is_call) {
        const char *func = get_func_name(target_addr);
        printf("0x%08x: %*scall [%s@0x%08x]\n", pc, ftrace_depth * 2, "", func, target_addr);
        ftrace_depth++;
    }

    if (is_ret) {
        const char *func = get_func_name(pc);
        if (ftrace_depth > 0) ftrace_depth--;
        printf("0x%08x: %*sret  [%s]\n", pc, ftrace_depth * 2, "", func);
    }
}
