#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

int printf(const char *fmt, ...) {
  static char buf[512];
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
      int is_l = 0;
      int zero_pad = 0;
      int width = 0;
      if (*f == '0'){zero_pad = 1; f++;}
      while (*f >= '0' && *f <= '9'){width = width * 10 + (*f - '0'); f++;}
      if (*f == 'l'){is_l = 1; f++;}
      switch (*f) {
        case 'd': {
          long n = is_l ? va_arg(ap, long) : va_arg(ap, int);
          char buf[32]; int i = 0;
          int neg = 0;
          unsigned long un;
          if (n < 0) { neg = 1; un = 0UL - (unsigned long)n; }
          else       { un = (unsigned long)n; }

          if (un == 0) { buf[i++] = '0'; }
          while (un > 0) { buf[i++] = un % 10 + '0'; un /= 10; }

          int pad = width - i - neg;
          char pad_ch = zero_pad ? '0' : ' ';

          if (neg && zero_pad) {*p++ = '-'; neg = 0;}
          while (pad-- > 0) { *p++ = pad_ch; }
          if (neg) {*p++ = '-';}

          while (i > 0) { *p++ = buf[--i]; }

          break;
        }
        case 'x':
        case 'X': {
          unsigned long n = is_l ? va_arg(ap, unsigned long) : va_arg(ap, unsigned int);
          const char *digits = (*f == 'X') ? "0123456789ABCDEF" : "0123456789abcdef";
          char buf[32]; int i = 0;
          if (n == 0) { buf[i++] = '0'; }
          while (n > 0) { buf[i++] = digits[n & 0xf]; n >>= 4; }

          int pad = width - i;
          char pad_ch = zero_pad ? '0' : ' ';
          while (pad-- > 0) { *p++ = pad_ch; }
          while (i > 0) { *p++ = buf[--i]; }
          break;
        }
        case 'u': {
          unsigned long n = is_l ? va_arg(ap, unsigned long) : va_arg(ap, unsigned int);
          char buf[32]; int i = 0;
          if (n == 0) { buf[i++] = '0'; }
          while (n > 0) { buf[i++] = n % 10 + '0'; n /= 10; }

          int pad = width - i;
          char pad_ch = zero_pad ? '0' : ' ';
          while (pad-- > 0) { *p++ = pad_ch; }
          while (i > 0) { *p++ = buf[--i]; }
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
