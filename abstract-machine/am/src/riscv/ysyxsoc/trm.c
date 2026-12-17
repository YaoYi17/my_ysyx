#include <am.h>
#include <klib-macros.h>
#include <stdio.h>
#include "../riscv.h"

#define UART_BASE     0x10000000L
#define UART_TX       0x0
#define UART_DL1      0x0
#define UART_DL2      0x1
#define UART_LCR      0x3
#define UART_LSR      0x5

#define UART_LCR_8N1  0x3
#define UART_LCR_DLAB 0x80
#define UART_LSR_TFE  0x20

extern char _heap_start, _heap_end;
extern char _ssbl[], _essbl[], _ssbl_lma[];
extern char _text[], _etext[], _text_lma[], _edata[], _bss_end[];


int main(const char *args);

Area heap = RANGE(&_heap_start, &_heap_end);
static const char mainargs[MAINARGS_MAX_LEN] = TOSTRING(MAINARGS_PLACEHOLDER); // defined in CFLAGS

static void uart_init() {
  uint16_t divisor = 1; // 仿真下设为 1 最快
  outb(UART_BASE + UART_LCR, UART_LCR_DLAB | UART_LCR_8N1); // 0x83: 打开 DLAB，8N1
  outb(UART_BASE + UART_DL2, (divisor >> 8) & 0xff);        // 先写除数高 8 位
  outb(UART_BASE + UART_DL1, divisor & 0xff);               // 再写除数低 8 位（触发装载）
  outb(UART_BASE + UART_LCR, UART_LCR_8N1);                 // 0x03: 关闭 DLAB，切回正常模式
}
void putch(char ch) {
  while ((inb(UART_BASE + UART_LSR) & UART_LSR_TFE) == 0); // 等待 FIFO 空
  outb(UART_BASE + UART_TX, ch);  
}

void halt(int code) {
  asm volatile ("mv a0, %0; ebreak;" :: "r" (code));
  while (1);
}

void _trm_init(void);

// 第一级（运行在 Flash）
__attribute__((section(".text.fsbl"), noinline))
void _fsbl(void) {
  const volatile uint32_t *src = (const volatile uint32_t *)_ssbl_lma;
  volatile uint32_t *dst       = (volatile uint32_t *)_ssbl;
  while ((uintptr_t)dst < (uintptr_t)_essbl) *dst++ = *src++;
}

// 第二级（运行在 SRAM）
__attribute__((section(".text.ssbl"), noinline, noreturn))
void _ssbl_entry(void) {

  volatile uint32_t *p   = (volatile uint32_t *)_text;
  volatile uint32_t *end = (volatile uint32_t *)_etext;
  while (p < end - 1) *p++ = 0x00000013; 
  *p = 0x00008067;                       
  ((void (*)(void))_text)();

  const volatile uint32_t *src = (const volatile uint32_t *)_text_lma;
  volatile uint32_t *dst       = (volatile uint32_t *)_text;
  while ((uintptr_t)dst < (uintptr_t)_edata) *dst++ = *src++;

  dst = (volatile uint32_t *)_edata;
  while ((uintptr_t)dst < (uintptr_t)_bss_end) *dst++ = 0;

  asm volatile("fence.i");

  // 直接远跳至 PSRAM 中的 _trm_init
  asm volatile("jr %0" :: "r"(_trm_init));
  __builtin_unreachable();
}

void _trm_init() {
  uart_init();

  uint32_t mvendorid, marchid;
  asm volatile("csrrs %0, mvendorid, x0" : "=r"(mvendorid));
  asm volatile("csrrs %0, marchid, x0" : "=r"(marchid));
  printf("mvendorid = 0x%08x\n", mvendorid);
  printf("marchid   = 0x%08x\n", marchid);

  int ret = main(mainargs);
  halt(ret);
}