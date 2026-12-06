#ifndef TIMER_H
#define TIMER_H

/* Agenda o primeiro tick e liga as interrupções de timer no modo S */
void timer_init(void);

/* Chamado por trap_handler a cada interrupção de timer do supervisor */
void timer_handle_irq(void);

/* Total de ticks (segundos) desde o boot */
unsigned long timer_ticks(void);

#endif
