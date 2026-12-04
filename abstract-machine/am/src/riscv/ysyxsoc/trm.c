#include <am.h>
#include <klib-macros.h>
#include <stdio.h>

extern char _heap_start, _heap_end;
extern char _data[], _edata[], _data_lma[];
extern char _bss_start[], _bss_end[];

int main(const char *args);

Area heap = RANGE(&_heap_start, &_heap_end);
static const char mainargs[MAINARGS_MAX_LEN] = TOSTRING(MAINARGS_PLACEHOLDER); // defined in CFLAGS

void putch(char ch) {
  *((volatile uint8_t *)0x10000000) = ch;
}

void halt(int code) {
  asm volatile ("mv a0, %0; ebreak;" :: "r" (code));
  while (1);
}

static void bootloader_init() {
  uint32_t *src = (uint32_t *)_data_lma;
  uint32_t *dst = (uint32_t *)_data;
  while ((uintptr_t)dst < (uintptr_t)_edata) {
    *dst++ = *src++;
  }
  for (uint32_t *p = (uint32_t *)_bss_start; (uintptr_t)p < (uintptr_t)_bss_end; p++) {
    *p = 0;
  }
}

void _trm_init() {
  bootloader_init();

  uint32_t mvendorid, marchid;
  asm volatile("csrrs %0, mvendorid, x0" : "=r"(mvendorid));
  asm volatile("csrrs %0, marchid, x0" : "=r"(marchid));
  //printf("mvendorid = 0x%08d\n", mvendorid);
  //printf("marchid   = 0x%08d\n", marchid);

  int ret = main(mainargs);
  halt(ret);
}