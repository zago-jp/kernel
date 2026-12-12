#include "uart.h"

#include "trap.h"

/* QEMU virt com um hart: UART ns16550a, fonte 10, contexto S do hart 0. */
#define UART0         0x10000000UL
#define PLIC0         0x0c000000UL
#define UART_IRQ      10
#define PLIC_S_ENABLE 0x2080
#define PLIC_S_LIMIT  0x201000
#define PLIC_S_CLAIM  0x201004

#define RBR 0
#define THR 0
#define IER 1
#define FCR 2
#define LCR 3
#define LSR 5

#define IER_RX          (1U << 0)
#define IER_LINE_STATUS (1U << 2)
#define FCR_ENABLE      (1U << 0)  /* Limiar de um byte. */
#define LCR_DLAB        (1U << 7)
#define LSR_RX_READY    (1U << 0)
#define LSR_OVERRUN     (1U << 1)
#define LSR_TX_IDLE     (1U << 5)
#define RX_CAPACITY     256U
#define RX_MASK         (RX_CAPACITY - 1)

static volatile unsigned char *const uart = (unsigned char *)UART0;
static volatile unsigned int *const plic = (unsigned int *)PLIC0;
static unsigned char rx_buffer[RX_CAPACITY];
static unsigned int rx_read;
static unsigned int rx_write;
static unsigned int rx_lost;
static int demo_quiet;

/* Ler LSR limpa o overrun. Contabilize-o também nas consultas de TX. */
static unsigned char uart_status(void)
{
    unsigned char status = uart[LSR];
    if (status & LSR_OVERRUN)
        rx_lost++;
    return status;
}

/* Configura a fonte externa antes de main habilitar SIE. */
void uart_init_rx(void)
{
    uart[LCR] &= ~LCR_DLAB;
    uart[IER] = 0;
    uart[FCR] = FCR_ENABLE;
    plic[UART_IRQ] = 1;
    plic[PLIC_S_ENABLE / 4] |= 1U << UART_IRQ;
    plic[PLIC_S_LIMIT / 4] = 0;
    uart[IER] = IER_RX | IER_LINE_STATUS;
    __asm__ volatile("fence iorw, iorw; csrs sie, %0"
                     : : "r"(1UL << 9) : "memory");
}

/* A leitura de RBR drena a FIFO e atende também seu timeout. */
void uart_handle_irq(void)
{
    unsigned int irq = plic[PLIC_S_CLAIM / 4];

    if (irq == UART_IRQ) {
        while (uart_status() & LSR_RX_READY) {
            unsigned char byte = uart[RBR];

            /* Se o anel lotou, preserve os bytes antigos e descarte o novo. */
            if (rx_write - rx_read == RX_CAPACITY) {
                rx_lost++;
            } else {
                rx_buffer[rx_write & RX_MASK] = byte;
                rx_write++;
            }
        }
    }

    if (irq != 0) {
        /* Entregue o complete depois de limpar a condição no dispositivo. */
        __asm__ volatile("fence iorw, iorw" ::: "memory");
        plic[PLIC_S_CLAIM / 4] = irq;
    }
}

/* Testa THR e entrega o byte com IRQs suspensas somente nesse trecho. */
static int uart_send_if_ready(char c)
{
    if (!(uart_status() & LSR_TX_IDLE))
        return 0;

    uart[THR] = c;
    return 1;
}

void uart_putc(char c)
{
    if (c == '\n')
        uart_putc('\r');

    for (;;) {
        unsigned long status = irq_save();
        int sent = uart_send_if_ready(c);
        irq_restore(status);
        if (sent)
            return;
    }
}

void uart_puts(const char *s)
{
    while (*s)
        uart_putc(*s++);
}

/* Pontos e letras podem ser omitidos quando o transmissor está ocupado. */
void uart_demo_putc(char c)
{
    unsigned long status = irq_save();
    if (!demo_quiet)
        uart_send_if_ready(c);
    irq_restore(status);
}

/* Preserva a tela do Snake sem suspender processos ou interrupções. */
void uart_demo_quiet(int quiet)
{
    unsigned long status = irq_save();
    demo_quiet = quiet;
    irq_restore(status);
}

/* Combina descartes do anel e ocorrências de overrun detectadas no hardware. */
unsigned int uart_rx_lost(void)
{
    unsigned long status = irq_save();
    unsigned int lost = rx_lost;
    irq_restore(status);
    return lost;
}

/* Espera com SIE disponível para que a IRQ possa produzir bytes. */
char uart_getc(void)
{
    int byte;
    do {
        byte = uart_try_getc();
    } while (byte < 0);
    return (char)byte;
}

/* A IRQ é a única leitora de RBR. Shell e Snake consomem o mesmo anel. */
int uart_try_getc(void)
{
    unsigned long status = irq_save();
    int byte = -1;

    if (rx_read != rx_write) {
        byte = rx_buffer[rx_read & RX_MASK];
        rx_read++;
    }
    irq_restore(status);
    return byte;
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
