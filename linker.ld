OUTPUT_ARCH(riscv)
ENTRY(_start)

/* Carregue código e dados em segmentos com permissões distintas. */
PHDRS
{
    text PT_LOAD FLAGS(5);  /* leitura e execução */
    data PT_LOAD FLAGS(6);  /* leitura e escrita */
}

SECTIONS
{
    /*
     * Na máquina "virt" do QEMU com OpenSBI:
     *   0x80000000 .. 0x801fffff -> firmware OpenSBI (modo M)
     *   0x80200000 ..            -> nosso kernel (modo S)
     */
    . = 0x80200000;

    .text : {
        *(.text.boot)   /* o código de boot vem primeiro */
        *(.text*)
    } :text
    .rodata : { *(.rodata*) *(.srodata*) } :text

    .data ALIGN(4096) : { *(.data*) *(.sdata*) } :data
    .bss : ALIGN(8) {
        __bss_start = .;

        *(.sbss*)
        *(.bss*)
        *(COMMON)

        . = ALIGN(8);
        __bss_end = .;
    } :data

    .stack (NOLOAD) : ALIGN(16) {
        . += 16384;
        __stack_top = .;
    } :data
}
