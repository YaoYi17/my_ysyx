#include "common.h"
#include <sys/time.h>

#define RTC_ADDR_LOW  0xa0000048
#define RTC_ADDR_HIGH 0xa000004c

#define MEM_SIZE 0x9000000
uint8_t mem[MEM_SIZE];

static uint64_t boot_us = 0;

uint8_t* guest_mem = mem;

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

void init_mem() {
    memset(mem, 0, MEM_SIZE);
}

long load_img(const char *img_file) {
    if (img_file == NULL) return 0;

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
    return size;
}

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
    
    /*
    uint32_t addr = ((uint32_t)raddr - 0x80000000)  & ~0x3u;
    if (addr < MEM_SIZE) return *(uint32_t *)(mem + addr);
    return 0;
    */
   uint32_t offset = paddr - 0x80000000;
    if (offset >= MEM_SIZE) return 0;

    switch (len) {
        case 1: return mem[offset];
        case 2: return *(uint16_t*)(mem + offset);
        case 4: return *(uint32_t*)(mem + offset);
        default: return 0;
    }
}
  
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
        } 
        return;
    }
    /*
    uint32_t addr = ((uint32_t)waddr - 0x80000000) & ~0x3u;
    if(addr >= MEM_SIZE)return;

    for(int i = 0; i < 4; i++){
        if ((wmask >> i) & 1) {
        mem[addr + i] = (wdata >> (i * 8)) & 0xFF;
        }
    }
    */
   uint32_t offset = paddr - 0x80000000;
    if (offset >= MEM_SIZE) return;

    for (int i = 0; i < 4; i++) {
        if (wmask & (1 << i)) {
            mem[offset + i] = (data >> (i * 8)) & 0xff;
        }
    }
    
    if (difftest_enabled){
        ref_difftest_memcpy(paddr, &wdata, 4, true);
    }
}