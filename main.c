#include "uart.h"
#include "printf.h"
#include "sbi.h"
#include "trap.h"
#include "timer.h"

extern char __bss_start[];
extern char __bss_end[];
extern char __stack_top[];

static int str_eq(const char *a, const char *b)
{
    while (*a && *b && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static unsigned long read_sstatus(void)
{
    unsigned long val;
    __asm__ volatile("csrr %0, sstatus" : "=r"(val));
    return val;
}

static void print_sbi_info(void)
{
    long spec = sbi_get_spec_version();
    long impl = sbi_get_impl_id();

    kprintf("SBI spec : %u.%u (0x%x)\n",
            (unsigned int)((spec >> 24) & 0x7f),
            (unsigned int)(spec & 0xffffff),
            (unsigned int)spec);
    kprintf("SBI impl : %u (%s)\n",
            (unsigned int)impl,
            impl == 1 ? "OpenSBI" : "outro");
}

int main(unsigned long hartid, void *dtb)
{
    char cmd[64];

    trap_init();
    timer_init();

    kprintf("ros3 (modo S sobre OpenSBI)\n");
    print_sbi_info();
    kprintf("Digite 'help' para ver os comandos.\n\n");

    for (;;) {
        kprintf("ros3> ");
        uart_gets(cmd, sizeof(cmd));

        if (cmd[0] == '\0')
            continue;

        if (str_eq(cmd, "help")) {
            kprintf("Comandos disponiveis:\n");
            kprintf("  help   - lista os comandos\n");
            kprintf("  info   - mostra informacoes da CPU e do boot\n");
            kprintf("  mem    - mostra enderecos do kernel na RAM\n");
            kprintf("  ticks  - mostra os segundos desde o boot\n");
            kprintf("  halt   - desliga a maquina via OpenSBI (SRST)\n");
            kprintf("  reboot - reinicia a maquina via OpenSBI (SRST)\n");
        } else if (str_eq(cmd, "info")) {
            kprintf("hartid  : %u\n", (unsigned int)hartid);
            kprintf("dtb     : %p\n", dtb);
            kprintf("sstatus : 0x%x\n", (unsigned int)read_sstatus());
            /*
             * Teste de exceção em modo S: mhartid é CSR de modo M.
             * Antes travava; agora trap_handler captura scause=2 e avança sepc += 4.
             */
            kprintf("Testando csrr mhartid em modo S...\n");
            unsigned long dummy = 0;
            __asm__ volatile("csrr %0, mhartid" : "=r"(dummy));
            (void)dummy;
        } else if (str_eq(cmd, "mem")) {
            kprintf("main        : %p\n", (void *)main);
            kprintf("__bss_start : %p\n", (void *)__bss_start);
            kprintf("__bss_end   : %p\n", (void *)__bss_end);
            kprintf("__stack_top : %p\n", (void *)__stack_top);
        } else if (str_eq(cmd, "ticks")) {
            kprintf("ticks   : %u\n", (unsigned int)timer_ticks());
        } else if (str_eq(cmd, "halt")) {
            kprintf("Desligando...\n");
            sbi_shutdown();
        } else if (str_eq(cmd, "reboot")) {
            kprintf("Reiniciando...\n");
            sbi_reboot();
        } else {
            kprintf("Comando desconhecido: '%s'. Digite 'help'.\n", cmd);
        }
    }
}
