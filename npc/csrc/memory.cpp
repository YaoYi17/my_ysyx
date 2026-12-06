#include "common.h"
#include <sys/time.h>

#define RTC_ADDR_LOW  0xa0000048
#define RTC_ADDR_HIGH 0xa000004c

#define FLASH_SIZE 0x1000000//16MB

#define MEM_SIZE 0x9000000

static uint8_t flash_mem[FLASH_SIZE];

uint8_t mem[MEM_SIZE];

static uint64_t boot_us = 0;

uint8_t* guest_mem = mem;

bool diff_skip = false;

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

void init_flash() {
    memset(flash_mem, 0, FLASH_SIZE);
    uint32_t *p = (uint32_t *)flash_mem;
    p[0] = 0x10000537; // lui  a0, 0x10000      (UART16550 基址 0x10000000)
    p[1] = 0x04100593; // addi a1, zero, 'A'    (0x41)
    p[2] = 0x00b50023; // sb   a1, 0(a0)        (向串口写 'A')
    p[3] = 0x00a00593; // addi a1, zero, '\n'   (0x0a)
    p[4] = 0x00b50023; // sb   a1, 0(a0)        (向串口写 '\n')
    p[5] = 0x00000513; // li   a0, 0            (exit code = 0)
    p[6] = 0x00100073; // ebreak
}

void init_mem() {
    init_flash();
    memset(mem, 0, MEM_SIZE);
    uint32_t *p = (uint32_t *)mem;
    p[0] = 0x10000537; // lui  a0, 0x10000      (UART16550 基址 0x10000000)
    p[1] = 0x04100593; // addi a1, zero, 'A'    (0x41)
    p[2] = 0x00b50023; // sb   a1, 0(a0)        (向串口写 'A')
    p[3] = 0x00000513; // li   a0, 0            (exit code = 0)
    p[4] = 0x00100073; // ebreak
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
    /*
    if (paddr >= 0x10000000 && paddr < 0x10000100) {
        diff_skip = true;
        switch (paddr) {
            case 0x10000005:  
                return 0x60;  
            case 0x10000000:  
                return 0;      
            default:
                // printf("[UART] read unknown offset 0x%08x\n", paddr);  // debug 用
                return 0;
        }
    }
    */
    /*
    // RTC
    if (paddr == RTC_ADDR_LOW || paddr == RTC_ADDR_HIGH) {
        diff_skip = true;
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
    */

    uint32_t addr = ((uint32_t)raddr - 0x80000000)  & ~0x3u;
    if (addr < MEM_SIZE) return *(uint32_t *)(mem + addr);
    return 0;
    
}
  
extern bool diff_skip;
extern "C" void uart_putc(int ch) {
    putchar(ch & 0xff);
    fflush(stdout);
    diff_skip = true; 
}
extern "C" void difftest_skip_mmio() {
    diff_skip = true;
}
extern "C" void pmem_write(uint32_t waddr, uint32_t wdata, uint8_t wmask){
    uint32_t paddr = (uint32_t) waddr;

    /*
    if (paddr >= 0x10000000 && paddr < 0x10000100) {
        diff_skip = true;
        if (paddr == 0x10000000) {
            if (wmask & 0x1) {
                char ch = (char)(wdata & 0xff);
                putchar(ch);
                fflush(stdout);
                // printf("[UART OUT] %c (0x%02x)\n", ch, (unsigned char)ch);
            }
        } 
        return;
    }
    */

    uint32_t addr = ((uint32_t)waddr - 0x80000000) & ~0x3u;
    if(addr >= MEM_SIZE)return;

    for(int i = 0; i < 4; i++){
        if ((wmask >> i) & 1) {
        mem[addr + i] = (wdata >> (i * 8)) & 0xFF;
        }
    }
    
}

extern "C" void mrom_read(int32_t raddr, int32_t *rdata) {
    uint32_t offset = ((uint32_t)raddr - 0x20000000u) & ~0x3u;
    if (offset < MEM_SIZE) {
        *rdata = *(int32_t *)(mem + offset);
    } else {
        *rdata = 0;
    }
}

extern "C" void flash_read(int32_t addr, int32_t *data) {
    uint32_t offset = (uint32_t)addr & ~0x3u;
    if (offset + 4 <= FLASH_SIZE) {
        *data = *(int32_t *)(flash_mem + offset);
    } else {
        printf("[FLASH] flash_read: addr 0x%08x out of bounds\n", addr);
        *data = 0;
    }
}

