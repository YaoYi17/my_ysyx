#include <common.h>
#include <elf.h>
#include <ftrace.h>

#ifdef CONFIG_FTRACE

typedef struct { 
    char name[64];
    paddr_t addr;
    size_t size;
} FtraceSymbol;

static FtraceSymbol *symbols = NULL;
static int symbol_count = 0;
static int depth = 0;

static const char* find_symbol(paddr_t addr){
    for (int i = 0; i < symbol_count; i++) {
        if(addr >= symbols[i].addr && addr < symbols[i].addr + symbols[i].size){
            return symbols[i].name;
        }
    
        if(symbols[i].addr == addr){
            return symbols[i].name;
        }
    }
    return "???";
}

void init_ftrace(const char *elf_file) {
  if (elf_file == NULL) return;

  FILE *fp = fopen(elf_file, "rb");
  Assert(fp, "Can not open '%s'", elf_file);

  Elf32_Ehdr ehdr;
  size_t ret = fread(&ehdr, sizeof(Elf32_Ehdr), 1, fp);
  assert(ret == 1);

  if (memcmp(ehdr.e_ident, ELFMAG, SELFMAG) != 0) {
    panic("Not a valid ELF file");
  }

  Elf32_Shdr *shdr = malloc(sizeof(Elf32_Shdr) * ehdr.e_shnum);
  fseek(fp, ehdr.e_shoff, SEEK_SET);
  ret = fread(shdr, sizeof(Elf32_Shdr), ehdr.e_shnum, fp);
  assert(ret == ehdr.e_shnum);

  Elf32_Shdr *symtab_sh = NULL;
  Elf32_Shdr *strtab_sh = NULL;

  for (int i = 0; i < ehdr.e_shnum; i++) {
    if (shdr[i].sh_type == SHT_SYMTAB) {
      symtab_sh = &shdr[i];
      strtab_sh = &shdr[shdr[i].sh_link];
    }
  }

  if (symtab_sh == NULL || strtab_sh == NULL) {
    panic("Symbol table or String table not found!");
  }

  int sym_num = symtab_sh->sh_size / sizeof(Elf32_Sym);
  Elf32_Sym *syms = malloc(symtab_sh->sh_size);
  fseek(fp, symtab_sh->sh_offset, SEEK_SET);
  ret = fread(syms, symtab_sh->sh_size, 1, fp);
  assert(ret == 1);

  char *strtab = malloc(strtab_sh->sh_size);
  fseek(fp, strtab_sh->sh_offset, SEEK_SET);
  ret = fread(strtab, strtab_sh->sh_size, 1, fp);
  assert(ret == 1);

  symbols = malloc(sizeof(FtraceSymbol) * sym_num);

  for (int i = 0; i < sym_num; i++) {
    if (ELF32_ST_TYPE(syms[i].st_info) == STT_FUNC) {
      const char *name = strtab + syms[i].st_name;
      
      strncpy(symbols[symbol_count].name, name, 63);
      symbols[symbol_count].addr = syms[i].st_value;
      symbols[symbol_count].size = syms[i].st_size;
      
      //Log("Ftrace: Loaded function [%s] at " FMT_PADDR ", size %zu", 
      //    symbols[symbol_count].name, symbols[symbol_count].addr, symbols[symbol_count].size);
      
      symbol_count++;
      //Log("Ftrace: Loaded [%s] at 0x%08x, size %d", symbols[symbol_count-1].name, (unsigned int)symbols[symbol_count-1].addr, (int)symbols[symbol_count-1].size);
    }
  }

  free(shdr);
  free(syms);
  free(strtab);
  fclose(fp);

  Log("Ftrace: Successfully loaded %d symbols from %s", symbol_count, elf_file);
}

void ftrace_record(paddr_t pc, paddr_t target, bool is_return) {
    if(is_return) {
        depth--;
        printf(FMT_PADDR ": %*sret [%s]\n", pc, depth * 2, "", find_symbol(pc));
    } else {
        printf(FMT_PADDR ": %*scall [%s@" FMT_PADDR "]\n", pc, depth * 2, "", find_symbol(target), target);
        depth++;
    }
}

#endif
