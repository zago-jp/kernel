    .section .text.boot
    .globl _start
_start:
    # O OpenSBI entrega a CPU em modo S (apenas no boot hart):
    #   a0 = id do hart (hartid)
    #   a1 = endereço da Device Tree (DTB)
    # Não tocamos em a0 nem em a1 abaixo, então eles chegam intactos
    # como argumentos de main(hartid, dtb).

    # Pilha
    la      sp, __stack_top

    # Zera o .bss (usa apenas t0 e t1, preservando a0 e a1)
    la      t0, __bss_start
    la      t1, __bss_end
1:  bgeu    t0, t1, 2f
    sd      zero, 0(t0)
    addi    t0, t0, 8
    j       1b
2:
    call    main

park:
    wfi
    j       park
