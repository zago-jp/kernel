#include "timer.h"
#include "sbi.h"
#include "trap.h"
#include "uart.h"

#define TIMER_INTERVAL TIMER_FREQ /* 10 MHz = 1 segundo */

static volatile unsigned long ticks = 0;

unsigned long timer_now(void)
{
    unsigned long val;
    __asm__ volatile("csrr %0, time" : "=r"(val));
    return val;
}

/* Arma a fatia de um segundo após preparar os processos. */
void timer_init(void)
{
    /* 1. Agenda o primeiro disparo */
    sbi_set_timer(timer_now() + TIMER_INTERVAL);

    /* 2. Liga a interrupção de timer do supervisor (sie.STIE, bit 5) */
    __asm__ volatile("csrs sie, %0" : : "r"(1UL << 5));

    /* 3. Liga interrupções globais no modo S (sstatus.SIE, bit 1) */
    __asm__ volatile("csrs sstatus, %0" : : "r"(SSTATUS_SIE) : "memory");
}

void timer_handle_irq(void)
{
    /* Reprogramar também limpa a pendência da interrupção atual */
    sbi_set_timer(timer_now() + TIMER_INTERVAL);

    ticks++;
    uart_demo_putc('.');
}

unsigned long timer_ticks(void)
{
    return ticks;
}
