#include <am.h>

#define CLINT_MTIME 0x02000000u

static uint64_t boot_time = 0;

static inline uint64_t read_mtime(void) {
  uint32_t hi, lo;
  do {
    hi = *(volatile uint32_t *)(CLINT_MTIME + 4);
    lo = *(volatile uint32_t *)(CLINT_MTIME + 0);
  } while (hi != *(volatile uint32_t *)(CLINT_MTIME + 4));
  return ((uint64_t)hi << 32) | lo;
}

void __am_timer_init() {
  boot_time = read_mtime();
}

void __am_timer_uptime(AM_TIMER_UPTIME_T *uptime) {
  uptime->us = read_mtime() - boot_time;
}

void __am_timer_rtc(AM_TIMER_RTC_T *rtc) {
  rtc->second = 0; rtc->minute = 0; rtc->hour = 0;
  rtc->day    = 0; rtc->month  = 0; rtc->year = 1900;
}