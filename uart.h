#ifndef UART_H
#define UART_H

void uart_init_rx(void);
void uart_handle_irq(void);
unsigned int uart_rx_lost(void);

void uart_demo_putc(char c);
void uart_demo_quiet(int quiet);

void uart_putc(char c);
void uart_puts(const char *s);
char uart_getc(void);
void uart_gets(char *buf, int max);

int uart_try_getc(void);

#endif
