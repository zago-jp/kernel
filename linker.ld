OUTPUT_ARCH(riscv)
ENTRY(_start)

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
    }
    .rodata : { *(.rodata*) }
    .data   : { *(.data*) }
    .bss : ALIGN(8) {
        __bss_start = .;

        *(.sbss*)
        *(.bss*)
        *(COMMON)

        . = ALIGN(8);
        __bss_end = .;
}

    . = ALIGN(16);
    . += 16384;         /* pilha de 16 KiB */
    __stack_top = .;
}
