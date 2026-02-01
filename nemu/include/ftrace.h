#ifndef __FTRACE_H__
#define __FTRACE_H__

#include <common.h>

void init_ftrace(const char *elf_file);

void ftrace_record(paddr_t pc, paddr_t target, bool is_return);

#endif
