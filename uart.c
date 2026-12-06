#include "uart.h"

/* UART 16550 da máquina "virt" do QEMU */
#define UART0        0x10000000UL
#define RBR          0          /* registrador de recepção (leitura) */
#define THR          0          /* registrador de transmissão (escrita) */
#define LSR          5          /* status da linha */
#define LSR_RX_READY (1 << 0)   /* bit 0 = 1 quando há byte recebido */
#define LSR_TX_IDLE  (1 << 5)   /* bit 5 = 1 quando THR está livre */

static volatile unsigned char *const uart = (unsigned char *)UART0;

void uart_putc(char c)
{
    if (c == '\n')
        uart_putc('\r');

    while (!(uart[LSR] & LSR_TX_IDLE))
        ;
    uart[THR] = c;
}

void uart_puts(const char *s)
{
    while (*s)
        uart_putc(*s++);
}

char uart_getc(void)
{
    while (!(uart[LSR] & LSR_RX_READY))
        ;
    return uart[RBR];
}

/*
 * Lê uma linha da UART até Enter ('\r' ou '\n') e guarda em 'buf' como
 * string terminada em '\0' (no máximo max - 1 caracteres).
 */
void uart_gets(char *buf, int max)
{
    int i = 0;

    for (;;) {
        char c = uart_getc();

        /* Enter encerra a leitura e fecha a string com '\0' */
        if (c == '\r' || c == '\n') {
            uart_putc('\n');
            buf[i] = '\0';
            return;
        }

        /*
         * Backspace ('\b' = ASCII 0x08) ou DEL (0x7f, enviado por terminais
         * macOS/Linux): remove do buffer e apaga na tela com "\b \b"
         * (recua o cursor, sobrescreve com espaço e recua novamente).
         */
        if (c == '\b' || c == 0x7f) {
            if (i > 0) {
                i--;
                uart_puts("\b \b");
            }
            continue;
        }

        /* Armazena no buffer (deixando espaço para '\0') e faz eco na tela */
        if (i < max - 1) {
            buf[i++] = c;
            uart_putc(c);
        }
    }
}
