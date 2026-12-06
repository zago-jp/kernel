#include "trap.h"
#include "printf.h"
#include "timer.h"

extern void trap_entry(void);

/* Código de interrupção (scause com bit 63 = 1) */
#define IRQ_S_TIMER           5

/* Códigos de exceção (scause com bit 63 = 0) */
#define EXC_INST_MISALIGNED   0
#define EXC_INST_ACCESS_FAULT 1
#define EXC_ILLEGAL_INST      2
#define EXC_BREAKPOINT        3
#define EXC_LOAD_MISALIGNED   4
#define EXC_LOAD_ACCESS_FAULT 5
#define EXC_STORE_MISALIGNED  6
#define EXC_STORE_ACCESS_FAULT 7
#define EXC_ECALL_UMODE       8
#define EXC_ECALL_SMODE       9
#define EXC_INST_PAGE_FAULT   12
#define EXC_LOAD_PAGE_FAULT   13
#define EXC_STORE_PAGE_FAULT  15

static unsigned long read_scause(void)
{
    unsigned long val;
    __asm__ volatile("csrr %0, scause" : "=r"(val));
    return val;
}

static unsigned long read_sepc(void)
{
    unsigned long val;
    __asm__ volatile("csrr %0, sepc" : "=r"(val));
    return val;
}

static void write_sepc(unsigned long val)
{
    __asm__ volatile("csrw sepc, %0" : : "r"(val));
}

static unsigned long read_stval(void)
{
    unsigned long val;
    __asm__ volatile("csrr %0, stval" : "=r"(val));
    return val;
}

static void write_stvec(unsigned long val)
{
    __asm__ volatile("csrw stvec, %0" : : "r"(val));
}

static const char *exception_name(unsigned long code)
{
    switch (code) {
    case EXC_INST_MISALIGNED:    return "endereco de instrucao desalinhado";
    case EXC_INST_ACCESS_FAULT:  return "falta de acesso a instrucao";
    case EXC_ILLEGAL_INST:       return "instrucao ilegal";
    case EXC_BREAKPOINT:         return "breakpoint";
    case EXC_LOAD_MISALIGNED:    return "leitura desalinhada";
    case EXC_LOAD_ACCESS_FAULT:  return "falta de acesso na leitura";
    case EXC_STORE_MISALIGNED:   return "escrita desalinhada";
    case EXC_STORE_ACCESS_FAULT: return "falta de acesso na escrita";
    case EXC_ECALL_UMODE:        return "ecall do modo U";
    case EXC_ECALL_SMODE:        return "ecall do modo S";
    case EXC_INST_PAGE_FAULT:    return "page fault de instrucao";
    case EXC_LOAD_PAGE_FAULT:    return "page fault de leitura";
    case EXC_STORE_PAGE_FAULT:   return "page fault de escrita";
    default:                     return "desconhecida";
    }
}

void trap_init(void)
{
    /* Os 2 bits baixos = 00 selecionam o modo Direct (todos os traps vão para trap_entry) */
    write_stvec((unsigned long)trap_entry);
}

void trap_handler(struct trap_frame *tf)
{
    (void)tf;
    unsigned long scause = read_scause();
    unsigned long sepc   = read_sepc();
    unsigned long stval  = read_stval();

    int is_interrupt = (scause >> 63) & 1;
    unsigned long code = scause & ~(1UL << 63);

    if (is_interrupt) {
        if (code == IRQ_S_TIMER) {
            timer_handle_irq();
        } else {
            kprintf("[trap] interrupcao nao tratada (code=%u)\n",
                    (unsigned int)code);
        }
        /* Interrupção: NÃO avança sepc; o sret volta para a instrução pausada */
        return;
    }

    switch (code) {
    case EXC_ILLEGAL_INST:
        kprintf("[trap] %s (scause=%u) em sepc=%p\n",
                exception_name(code), (unsigned int)code, (void *)sepc);
        /*
         * Avança sepc em 4 bytes (tamanho da instrução ilegal) para não
         * reexecutar a mesma instrução em loop infinito ao voltar com sret.
         */
        write_sepc(sepc + 4);
        break;

    default:
        kprintf("[trap] excecao fatal: %s (scause=%u) em sepc=%p stval=%p\n",
                exception_name(code), (unsigned int)code,
                (void *)sepc, (void *)stval);
        for (;;)
            __asm__ volatile("wfi");
    }
}
