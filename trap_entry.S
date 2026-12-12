#include "trap.h"

    .section .text
    .globl trap_entry
    .balign 4               # stvec em modo Direct exige alinhamento de 4 bytes

# Monta o frame na pilha interrompida, mantendo o alinhamento da ABI.
trap_entry:
    addi    sp, sp, -TF_SIZE

    sd      ra , TF_RA(sp)    # x1
    sd      gp , TF_GP(sp)    # x3
    sd      tp , TF_TP(sp)    # x4
    sd      t0 , TF_T0(sp)    # x5
    sd      t1 , TF_T1(sp)    # x6
    sd      t2 , TF_T2(sp)    # x7
    sd      s0 , TF_S0(sp)    # x8
    sd      s1 , TF_S1(sp)    # x9
    sd      a0 , TF_A0(sp)    # x10
    sd      a1 , TF_A1(sp)    # x11
    sd      a2 , TF_A2(sp)    # x12
    sd      a3 , TF_A3(sp)    # x13
    sd      a4 , TF_A4(sp)    # x14
    sd      a5 , TF_A5(sp)    # x15
    sd      a6 , TF_A6(sp)    # x16
    sd      a7 , TF_A7(sp)    # x17
    sd      s2 , TF_S2(sp)    # x18
    sd      s3 , TF_S3(sp)    # x19
    sd      s4 , TF_S4(sp)    # x20
    sd      s5 , TF_S5(sp)    # x21
    sd      s6 , TF_S6(sp)    # x22
    sd      s7 , TF_S7(sp)    # x23
    sd      s8 , TF_S8(sp)    # x24
    sd      s9 , TF_S9(sp)    # x25
    sd      s10, TF_S10(sp)    # x26
    sd      s11, TF_S11(sp)    # x27
    sd      t3 , TF_T3(sp)    # x28
    sd      t4 , TF_T4(sp)    # x29
    sd      t5 , TF_T5(sp)    # x30
    sd      t6 , TF_T6(sp)    # x31

    # t0 já foi salvo. Use-o para recuperar o sp anterior e ler os CSRs.
    addi    t0, sp, TF_SIZE
    sd      t0, TF_SP(sp)
    csrr    t0, sepc
    sd      t0, TF_SEPC(sp)
    csrr    t0, sstatus
    sd      t0, TF_SSTATUS(sp)

    mv      a0, sp
    call    trap_handler

    # O retorno aponta para o frame escolhido. SIE só volta em sret.
    mv      sp, a0
    ld      t0, TF_SEPC(sp)
    csrw    sepc, t0
    ld      t0, TF_SSTATUS(sp)
    andi    t0, t0, ~SSTATUS_SIE
    csrw    sstatus, t0

    ld      ra , TF_RA(sp)
    ld      gp , TF_GP(sp)
    ld      tp , TF_TP(sp)
    ld      t0 , TF_T0(sp)
    ld      t1 , TF_T1(sp)
    ld      t2 , TF_T2(sp)
    ld      s0 , TF_S0(sp)
    ld      s1 , TF_S1(sp)
    ld      a0 , TF_A0(sp)
    ld      a1 , TF_A1(sp)
    ld      a2 , TF_A2(sp)
    ld      a3 , TF_A3(sp)
    ld      a4 , TF_A4(sp)
    ld      a5 , TF_A5(sp)
    ld      a6 , TF_A6(sp)
    ld      a7 , TF_A7(sp)
    ld      s2 , TF_S2(sp)
    ld      s3 , TF_S3(sp)
    ld      s4 , TF_S4(sp)
    ld      s5 , TF_S5(sp)
    ld      s6 , TF_S6(sp)
    ld      s7 , TF_S7(sp)
    ld      s8 , TF_S8(sp)
    ld      s9 , TF_S9(sp)
    ld      s10, TF_S10(sp)
    ld      s11, TF_S11(sp)
    ld      t3 , TF_T3(sp)
    ld      t4 , TF_T4(sp)
    ld      t5 , TF_T5(sp)
    ld      t6 , TF_T6(sp)

    # O último acesso ao frame repõe a pilha do processo.
    ld      sp, TF_SP(sp)
    sret

    .globl trap_probe_mhartid
trap_probe_mhartid:
    # O símbolo marca exatamente a instrução de 4 bytes da sondagem.
    csrr    a0, mhartid
    ret
