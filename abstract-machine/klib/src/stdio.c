#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

int printf(const char *fmt, ...) {
  char buf[2048];
  va_list ap;
  va_start(ap, fmt);
  int len = vsprintf(buf, fmt, ap);
  va_end(ap);

  for (int i = 0; i < len; i++){
    putch(buf[i]);
  }
  return len;
}

int vsprintf(char *out, const char *fmt, va_list ap) {
  char *p = out;
  const char *f = fmt;
  while (*f) {
    if (*f == '%') { 
      f++;
      switch (*f) {
        case 'd': {
          int n = va_arg(ap, int);
          if (n == 0) { *p++ = '0'; } 
          else {
            if (n < 0) { *p++ = '-'; n = -n; }
            char buf[32]; int i = 0;
            while (n > 0) { buf[i++] = n % 10 + '0'; n /= 10; }
            while (i > 0) { *p++ = buf[--i]; }
          }
          break;
        }
        case 's': { 
          char *s = va_arg(ap, char *);
          if (s == NULL) s = "(null)";
          while (*s) { *p++ = *s++; }
          break;
        }
        case 'c': { 
          *p++ = (char)va_arg(ap, int);
          break;
        }
        case '%': { 
          *p++ = '%';
          break;
        }
        default:
          // 删掉 panic，遇到不支持的格式只打印一个问号，防止系统崩溃
          *p++ = '?'; 
          break;
      } 
    } else {
      *p++ = *f;
    }
    f++;
  }
  *p = '\0';
  return p - out;
}


int sprintf(char *out, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int len = vsprintf(out, fmt, ap);
  va_end(ap);
  return len;
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
