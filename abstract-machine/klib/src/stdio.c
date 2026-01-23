#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

int printf(const char *fmt, ...) {
  panic("Not implemented");
}

int vsprintf(char *out, const char *fmt, va_list ap) {
  panic("Not implemented");
}

int sprintf(char *out, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);

  char *p = out;
  const char *f = fmt;
  while (*f) {
    if (*f == '%') {
      f++;
      switch (*f) {
        case 'd':
          int n = va_arg(ap, int);
          if (n == 0){
            *p++ = '0';
          }else{
            if (n < 0){
              *p++ = '-';
              n = -n;
            }
            char buf[32];
            int i = 0;
            while (n > 0){
              buf[i++] = n % 10 + '0';
              n /= 10;
            }
            while (i > 0){
              *p++ = buf[--i];
            }
            break;
          }
        case 's':{
          char *s = va_arg(ap, char *);
          while (*s)
          {
            *p++ = *s++;
          }
          break;
        }
        default:
          panic("Not implemented");
      }
    }else{
      *p++ = *f;
    }
    f++;
  }
  *p = '\0';
  va_end(ap);
  return p - out;
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
