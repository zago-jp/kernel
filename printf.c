#include <stdarg.h>
#include "printf.h"
#include "uart.h"

static void print_uint(unsigned long n, unsigned int base)
{
    const char digits[] = "0123456789abcdef";
    char buf[24];
    int i = 0;

    if (n == 0) {
        uart_putc('0');
        return;
    }

    while (n > 0) {
        buf[i++] = digits[n % base];
        n /= base;
    }

    while (i > 0)
        uart_putc(buf[--i]);
}

static void print_int(long n)
{
    unsigned long u;

    if (n < 0) {
        uart_putc('-');
        u = -(unsigned long)n;
    } else {
        u = (unsigned long)n;
    }

    print_uint(u, 10);
}

void kprintf(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);

    for (; *fmt; fmt++) {
        if (*fmt != '%') {
            uart_putc(*fmt);
            continue;
        }

        fmt++;
        if (*fmt == '\0')
            break;

        switch (*fmt) {
        case 'c':
            uart_putc((char)va_arg(ap, int));
            break;
        case 's': {
            const char *s = va_arg(ap, const char *);
            uart_puts(s ? s : "(null)");
            break;
        }
        case 'd':
            print_int(va_arg(ap, int));
            break;
        case 'u':
            print_uint(va_arg(ap, unsigned int), 10);
            break;
        case 'x':
            print_uint(va_arg(ap, unsigned int), 16);
            break;
        case 'p':
            uart_puts("0x");
            print_uint((unsigned long)va_arg(ap, void *), 16);
            break;
        case '%':
            uart_putc('%');
            break;
        default:
            uart_putc('%');
            uart_putc(*fmt);
            break;
        }
    }

    va_end(ap);
}
