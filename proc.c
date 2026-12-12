#include "proc.h"
#include "trap.h"
#include "timer.h"
#include "uart.h"

#define PROC_STACK_SIZE 4096
#define PRINT_INTERVAL (TIMER_FREQ / 5)

struct process_stack {
    unsigned char space[PROC_STACK_SIZE - TF_SIZE];
    struct trap_frame initial;
};

_Static_assert(sizeof(struct process_stack) == PROC_STACK_SIZE,
               "tamanho da pilha do processo");

static struct process_stack stack_a;
static struct process_stack stack_b;

static struct process processes[PROC_COUNT] = {
    { .pid = 0, .name = "shell" },
    { .pid = 1, .name = "proc_a" },
    { .pid = 2, .name = "proc_b" },
};
static unsigned int current;

/* Cada emissão usa tempo de hardware, inclusive após uma pausa pelo timer. */
static void print_loop(char letter)
{
    unsigned long last = timer_now() - PRINT_INTERVAL;

    for (;;) {
        unsigned long now = timer_now();
        if (now - last >= PRINT_INTERVAL) {
            uart_demo_putc(letter);
            last = now;
        }
    }
}

static void proc_a(void)
{
    print_loop('A');
}

static void proc_b(void)
{
    print_loop('B');
}

static void proc_returned(void)
{
    uart_puts("\n[proc] retorno inesperado\n");
    for (;;)
        __asm__ volatile("wfi");
}

/* A BSS zerada fornece os GPRs iniciais. O frame ocupa o topo da pilha. */
static void prepare_process(struct process *proc, struct process_stack *stack,
                            void (*entry)(void))
{
    struct trap_frame *frame = &stack->initial;
    unsigned long status;

    __asm__ volatile("mv %0, gp" : "=r"(frame->gp));
    __asm__ volatile("mv %0, tp" : "=r"(frame->tp));
    __asm__ volatile("csrr %0, sstatus" : "=r"(status));
    frame->sp = (unsigned long)(frame + 1);
    frame->ra = (unsigned long)proc_returned;
    frame->sepc = (unsigned long)entry;
    frame->sstatus = (status & ~SSTATUS_SIE) | SSTATUS_SPP | SSTATUS_SPIE;
    proc->frame = frame;
    proc->last_sepc = frame->sepc;
}

/* O shell já usa a pilha de boot. Seu frame chega no primeiro tick. */
void proc_init(void)
{
    current = 0;
    prepare_process(&processes[1], &stack_a, proc_a);
    prepare_process(&processes[2], &stack_b, proc_b);
}

/* Chamado apenas pelo timer, com IRQs de supervisor desabilitadas. */
struct trap_frame *proc_schedule(struct trap_frame *frame)
{
    processes[current].frame = frame;
    processes[current].last_sepc = frame->sepc;
    current = (current + 1) % PROC_COUNT;
    return processes[current].frame;
}

/* Copia os valores com a tabela estável, sem prolongar a seção até a impressão. */
unsigned int proc_snapshot(struct process snapshot[PROC_COUNT])
{
    unsigned long status = irq_save();
    unsigned int running = current;

    for (unsigned int i = 0; i < PROC_COUNT; i++)
        snapshot[i] = processes[i];

    irq_restore(status);
    return running;
}
