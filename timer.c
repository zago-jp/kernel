#include "timer.h"
#include "sbi.h"
#include "trap.h"
#include "uart.h"

static unsigned long interval = TIMER_FREQ;
static unsigned long epoch;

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
    epoch = timer_now();
    sbi_set_timer(epoch + interval);

    /* 2. Liga a interrupção de timer do supervisor (sie.STIE, bit 5) */
    __asm__ volatile("csrs sie, %0" : : "r"(1UL << 5));

    /* 3. Liga interrupções globais no modo S (sstatus.SIE, bit 1) */
    __asm__ volatile("csrs sstatus, %0" : : "r"(SSTATUS_SIE) : "memory");
}

void timer_handle_irq(void)
{
    /* Reprogramar também limpa a pendência da interrupção atual */
    unsigned long now = timer_now();
    sbi_set_timer(now + interval);
    unsigned long seconds = (now - epoch) / TIMER_FREQ;
    if (seconds != ticks) {
        ticks = seconds;
        uart_demo_putc('.');
    }
}

unsigned long timer_ticks(void)
{
    return ticks;
}

// Com três processos, uma fatia de 1 s deixaria o jogo parado por dois segundos.
void timer_game_mode(int active)
{
    unsigned long status = irq_save();
    interval = active ? TIMER_FREQ / 50 : TIMER_FREQ;
    sbi_set_timer(timer_now() + interval);
    irq_restore(status);
}
