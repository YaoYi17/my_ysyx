#ifndef __MEMORY_H__
#define __MEMORY_H__

#include "common.h"

// ysyxSoC 物理地址空间定义
#define SRAM_BASE   0x0f000000u
#define SRAM_SIZE   0x00002000u   // 8KB (位于 SoC RTL 内部)

#define MROM_BASE   0x20000000u
#define MROM_SIZE   0x00001000u   // 4KB

#define FLASH_BASE  0x30000000u
#define FLASH_SIZE  0x01000000u   // 16MB

#define PSRAM_BASE  0x80000000u
#define PSRAM_SIZE  0x00400000u   // 4MB

#define SDRAM_BASE  0xa0000000u
#define SDRAM_SIZE  0x08000000u   // 128MB

#define PMEM_BASE   0x80000000u
#define PMEM_SIZE   0x08000000u   // 128MB (riscv32e-npc)

// 判断地址是否属于常规存储区（非 UART/CLINT/GPIO 等 MMIO 外设）
static inline bool is_normal_memory(paddr_t addr) {
#ifdef NPC_SIM
    return (addr - PMEM_BASE < PMEM_SIZE);
#else
    return (addr - SRAM_BASE  < SRAM_SIZE)  ||
           (addr - MROM_BASE  < MROM_SIZE)  ||
           (addr - FLASH_BASE < FLASH_SIZE) ||
           (addr - PSRAM_BASE < PSRAM_SIZE) ||
           (addr - SDRAM_BASE < SDRAM_SIZE);
#endif
}

void     init_mem();
long     load_img(const char *img_file);
uint8_t *guest_to_host(paddr_t paddr);
word_t   paddr_read(paddr_t addr, int len);
void     paddr_write(paddr_t addr, int len, word_t data);

#endif
