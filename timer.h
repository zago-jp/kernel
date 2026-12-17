#ifndef TIMER_H
#define TIMER_H

#define TIMER_FREQ 10000000UL

/* Agenda o primeiro tick e liga as interrupções de timer no modo S */
void timer_init(void);
void timer_game_mode(int active);

/* Chamado por trap_handler a cada interrupção de timer do supervisor */
void timer_handle_irq(void);

/* Total de ticks (segundos) desde o boot */
unsigned long timer_ticks(void);

// Retorna o valor do contador de hardware.
unsigned long timer_now(void);

#endif
