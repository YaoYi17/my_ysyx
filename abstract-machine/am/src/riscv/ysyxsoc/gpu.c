#include <am.h>

#define FB_ADDR 0x21000000L
#define SCREEN_W 640
#define SCREEN_H 480

void __am_gpu_config(AM_GPU_CONFIG_T *cfg) {
  *cfg = (AM_GPU_CONFIG_T) {
    .present   = true,
    .has_accel = false,
    .width     = SCREEN_W,
    .height    = SCREEN_H,
    .vmemsz    = SCREEN_W * SCREEN_H * sizeof(uint32_t)
  };
}

void __am_gpu_fbdraw(AM_GPU_FBDRAW_T *ctl) {
  volatile uint32_t *fb = (uint32_t *)FB_ADDR;
  uint32_t *pixels = (uint32_t *)ctl->pixels;
  int x = ctl->x, y = ctl->y, w = ctl->w, h = ctl->h;

  for (int j = 0; j < h; j++) {
    for (int i = 0; i < w; i++) {
      fb[(y + j) * SCREEN_W + (x + i)] = pixels[j * w + i];
    }
  }
}

void __am_gpu_status(AM_GPU_STATUS_T *status) {
  status->ready = true;
}