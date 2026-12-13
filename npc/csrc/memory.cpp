#include "memory.h"
#include <assert.h>
#include <string.h>

struct MemRegion {
    const char *name;
    paddr_t     base;
    uint32_t    size;
    uint8_t    *data;
    bool        readonly;
};



#ifdef NPC_SIM 
static uint8_t pmem_buf[PMEM_SIZE];
static const MemRegion mem_regions[] ={
    {"pmem", PMEM_BASE, PMEM_SIZE, pmem_buf, false},
};
#else
static uint8_t mrom_mem [MROM_SIZE];
static uint8_t flash_mem[FLASH_SIZE];
static uint8_t psram_mem[PSRAM_SIZE];
static uint8_t sdram_mem[SDRAM_SIZE];
static const MemRegion mem_regions[] = {
    {"mrom",  MROM_BASE,  MROM_SIZE,  mrom_mem,  true },
    {"flash", FLASH_BASE, FLASH_SIZE, flash_mem, true },
    {"psram", PSRAM_BASE, PSRAM_SIZE, psram_mem, false},
    {"sdram", SDRAM_BASE, SDRAM_SIZE, sdram_mem, false},
};
#endif

#ifdef NPC_SIM
#define IMG_BASE  PMEM_BASE
#define IMG_SIZE  PMEM_SIZE
#define img_buf   pmem_buf
#else
#define IMG_BASE  FLASH_BASE
#define IMG_SIZE  FLASH_SIZE
#define img_buf   flash_mem
#endif

// 未指定镜像时的内置最小测试程序：向 UART16550 (0x10000000) 输出 'A' 后 ebreak
static const uint32_t builtin_img[] = {
    0x10000537, // lui  a0, 0x10000
    0x04100593, // addi a1, zero, 'A'
    0x00b50023, // sb   a1, 0(a0)
    0x00000513, // li   a0, 0
    0x00100073, // ebreak
};

static const MemRegion *find_region(paddr_t addr, int len) {
    for (int i = 0; i < ARRLEN(mem_regions); i++) {
        if (addr >= mem_regions[i].base) {
            uint64_t offset = (uint64_t)addr - mem_regions[i].base;
            if (offset + (uint64_t)len <= mem_regions[i].size) {
                return &mem_regions[i];
            }
        }
    }
    return nullptr;
}

void init_mem() {
    #ifdef NPC_SIM
    memset(pmem_buf,  0, sizeof(pmem_buf));
    memcpy(pmem_buf, builtin_img, sizeof(builtin_img));
    #else
    memset(mrom_mem,  0, sizeof(mrom_mem));
    memset(flash_mem, 0, sizeof(flash_mem));
    memset(psram_mem, 0, sizeof(psram_mem));
    memset(sdram_mem, 0, sizeof(sdram_mem));
    memcpy(mrom_mem,  builtin_img, sizeof(builtin_img));
    memcpy(flash_mem, builtin_img, sizeof(builtin_img));
    #endif
}

long load_img(const char *img_file) {
    if (img_file == nullptr) {
        printf("[Memory] No image given, using built-in test program.\n");
        return (long)sizeof(builtin_img);
    }

    FILE *fp = fopen(img_file, "rb");
    if (fp == nullptr) {
        panic("Can't open image file: %s", img_file);
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    assert(size >= 0 && (uint64_t)size <= IMG_SIZE);

    memset(img_buf, 0, IMG_SIZE);

    size_t ret = fread(img_buf, 1, (size_t)size, fp);
    fclose(fp);

    if (ret != (size_t)size) {
        panic("Read image error! Expected %ld bytes, got %zu", size, ret);
    }

    printf("[Memory] Loaded image: %s (%ld bytes) -> Mem 0x%08x\n",
           img_file, size, IMG_BASE);
    return size;
}

uint8_t *guest_to_host(paddr_t paddr) {
    const MemRegion *r = find_region(paddr, 1);
    return r ? (r->data + (paddr - r->base)) : nullptr;
}

word_t paddr_read(paddr_t addr, int len) {
    const MemRegion *r = find_region(addr, len);
    if (!r) {
        fprintf(stderr, "[Memory] Out-of-bounds read at 0x%08x (len=%d)\n", addr, len);
        return 0;
    }
    const uint8_t *p = r->data + (addr - r->base);
    switch (len) {
        case 1: return *(const uint8_t  *)p;
        case 2: return *(const uint16_t *)p;
        case 4: return *(const uint32_t *)p;
        default: panic("Unsupported read length: %d", len);
    }
}

void paddr_write(paddr_t addr, int len, word_t data) {
    const MemRegion *r = find_region(addr, len);
    if (!r) {
        fprintf(stderr, "[Memory] Out-of-bounds write at 0x%08x (len=%d, data=0x%08x)\n",
                addr, len, data);
        return;
    }
    if (r->readonly) {
        fprintf(stderr, "[Memory] Ignored write to read-only region '%s' at 0x%08x\n",
                r->name, addr);
        return;
    }
    uint8_t *p = r->data + (addr - r->base);
    switch (len) {
        case 1: *(uint8_t  *)p = (uint8_t)data;  return;
        case 2: *(uint16_t *)p = (uint16_t)data; return;
        case 4: *(uint32_t *)p = (uint32_t)data; return;
        default: panic("Unsupported write length: %d", len);
    }
}


