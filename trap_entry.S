    .section .text
    .globl trap_entry
    .balign 4               # stvec em modo Direct exige alinhamento de 4 bytes

# Ponto de entrada de todos os traps (exceções e interrupções) em modo S.
# Salva os 31 registradores na pilha (trap frame de 32 * 8 = 256 bytes,
# mantendo o alinhamento de 16 bytes da ABI RISC-V), chama trap_handler(tf),
# restaura tudo e volta com sret.
trap_entry:
    addi    sp, sp, -256

    sd      ra,    8(sp)    # x1
    sd      gp,   24(sp)    # x3
    sd      tp,   32(sp)    # x4
    sd      t0,   40(sp)    # x5
    sd      t1,   48(sp)    # x6
    sd      t2,   56(sp)    # x7
    sd      s0,   64(sp)    # x8
    sd      s1,   72(sp)    # x9
    sd      a0,   80(sp)    # x10
    sd      a1,   88(sp)    # x11
    sd      a2,   96(sp)    # x12
    sd      a3,  104(sp)    # x13
    sd      a4,  112(sp)    # x14
    sd      a5,  120(sp)    # x15
    sd      a6,  128(sp)    # x16
    sd      a7,  136(sp)    # x17
    sd      s2,  144(sp)    # x18
    sd      s3,  152(sp)    # x19
    sd      s4,  160(sp)    # x20
    sd      s5,  168(sp)    # x21
    sd      s6,  176(sp)    # x22
    sd      s7,  184(sp)    # x23
    sd      s8,  192(sp)    # x24
    sd      s9,  200(sp)    # x25
    sd      s10, 208(sp)    # x26
    sd      s11, 216(sp)    # x27
    sd      t3,  224(sp)    # x28
    sd      t4,  232(sp)    # x29
    sd      t5,  240(sp)    # x30
    sd      t6,  248(sp)    # x31

    # Só salvamos o sp original agora porque precisamos de um registrador
    # livre (t0) para recompor (sp + 256) sem destruir o t0 original,
    # que já foi guardado em 40(sp).
    addi    t0, sp, 256
    sd      t0,   16(sp)    # x2 (sp)

    # Chama trap_handler(struct trap_frame *tf) em C
    mv      a0, sp
    call    trap_handler

    # Restaura os registradores salvos
    ld      ra,    8(sp)
    ld      gp,   24(sp)
    ld      tp,   32(sp)
    ld      t0,   40(sp)
    ld      t1,   48(sp)
    ld      t2,   56(sp)
    ld      s0,   64(sp)
    ld      s1,   72(sp)
    ld      a0,   80(sp)
    ld      a1,   88(sp)
    ld      a2,   96(sp)
    ld      a3,  104(sp)
    ld      a4,  112(sp)
    ld      a5,  120(sp)
    ld      a6,  128(sp)
    ld      a7,  136(sp)
    ld      s2,  144(sp)
    ld      s3,  152(sp)
    ld      s4,  160(sp)
    ld      s5,  168(sp)
    ld      s6,  176(sp)
    ld      s7,  184(sp)
    ld      s8,  192(sp)
    ld      s9,  200(sp)
    ld      s10, 208(sp)
    ld      s11, 216(sp)
    ld      t3,  224(sp)
    ld      t4,  232(sp)
    ld      t5,  240(sp)
    ld      t6,  248(sp)

    addi    sp, sp, 256
    sret
