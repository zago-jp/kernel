#ifndef TRAP_H
#define TRAP_H

#define TF_ZERO    0
#define TF_RA      8
#define TF_SP      16
#define TF_GP      24
#define TF_TP      32
#define TF_T0      40
#define TF_T1      48
#define TF_T2      56
#define TF_S0      64
#define TF_S1      72
#define TF_A0      80
#define TF_A1      88
#define TF_A2      96
#define TF_A3      104
#define TF_A4      112
#define TF_A5      120
#define TF_A6      128
#define TF_A7      136
#define TF_S2      144
#define TF_S3      152
#define TF_S4      160
#define TF_S5      168
#define TF_S6      176
#define TF_S7      184
#define TF_S8      192
#define TF_S9      200
#define TF_S10     208
#define TF_S11     216
#define TF_T3      224
#define TF_T4      232
#define TF_T5      240
#define TF_T6      248
#define TF_SEPC    256
#define TF_SSTATUS 264
#define TF_SIZE    272

#define SSTATUS_SIE  0x002
#define SSTATUS_SPIE 0x020
#define SSTATUS_SPP  0x100

#ifndef __ASSEMBLER__
#include <stddef.h>

/* Layout compartilhado com trap_entry.S. */
struct __attribute__((aligned(16))) trap_frame {
    unsigned long zero;     /* slot 0 (reservado / x0) */
    unsigned long ra;       /* x1  */
    unsigned long sp;       /* x2  */
    unsigned long gp;       /* x3  */
    unsigned long tp;       /* x4  */
    unsigned long t0;       /* x5  */
    unsigned long t1;       /* x6  */
    unsigned long t2;       /* x7  */
    unsigned long s0;       /* x8  */
    unsigned long s1;       /* x9  */
    unsigned long a0;       /* x10 */
    unsigned long a1;       /* x11 */
    unsigned long a2;       /* x12 */
    unsigned long a3;       /* x13 */
    unsigned long a4;       /* x14 */
    unsigned long a5;       /* x15 */
    unsigned long a6;       /* x16 */
    unsigned long a7;       /* x17 */
    unsigned long s2;       /* x18 */
    unsigned long s3;       /* x19 */
    unsigned long s4;       /* x20 */
    unsigned long s5;       /* x21 */
    unsigned long s6;       /* x22 */
    unsigned long s7;       /* x23 */
    unsigned long s8;       /* x24 */
    unsigned long s9;       /* x25 */
    unsigned long s10;      /* x26 */
    unsigned long s11;      /* x27 */
    unsigned long t3;       /* x28 */
    unsigned long t4;       /* x29 */
    unsigned long t5;       /* x30 */
    unsigned long t6;       /* x31 */
    unsigned long sepc;
    unsigned long sstatus;
};

#define TF_CHECK(field, offset) \
    _Static_assert(offsetof(struct trap_frame, field) == offset, #field)
TF_CHECK(zero, TF_ZERO);
TF_CHECK(ra, TF_RA);
TF_CHECK(sp, TF_SP);
TF_CHECK(gp, TF_GP);
TF_CHECK(tp, TF_TP);
TF_CHECK(t0, TF_T0);
TF_CHECK(t1, TF_T1);
TF_CHECK(t2, TF_T2);
TF_CHECK(s0, TF_S0);
TF_CHECK(s1, TF_S1);
TF_CHECK(a0, TF_A0);
TF_CHECK(a1, TF_A1);
TF_CHECK(a2, TF_A2);
TF_CHECK(a3, TF_A3);
TF_CHECK(a4, TF_A4);
TF_CHECK(a5, TF_A5);
TF_CHECK(a6, TF_A6);
TF_CHECK(a7, TF_A7);
TF_CHECK(s2, TF_S2);
TF_CHECK(s3, TF_S3);
TF_CHECK(s4, TF_S4);
TF_CHECK(s5, TF_S5);
TF_CHECK(s6, TF_S6);
TF_CHECK(s7, TF_S7);
TF_CHECK(s8, TF_S8);
TF_CHECK(s9, TF_S9);
TF_CHECK(s10, TF_S10);
TF_CHECK(s11, TF_S11);
TF_CHECK(t3, TF_T3);
TF_CHECK(t4, TF_T4);
TF_CHECK(t5, TF_T5);
TF_CHECK(t6, TF_T6);
TF_CHECK(sepc, TF_SEPC);
TF_CHECK(sstatus, TF_SSTATUS);
#undef TF_CHECK
_Static_assert(sizeof(struct trap_frame) == TF_SIZE, "tamanho do trap frame");
_Static_assert(_Alignof(struct trap_frame) == 16 && TF_SIZE % 16 == 0,
               "alinhamento do trap frame");

void trap_init(void);
struct trap_frame *trap_handler(struct trap_frame *tf);
void trap_probe_mhartid(void);

/* Seção crítica local ao hart, com barreira para o compilador. */
static inline unsigned long irq_save(void)
{
    unsigned long status;
    __asm__ volatile("csrrc %0, sstatus, %1"
                     : "=r"(status) : "r"(SSTATUS_SIE) : "memory");
    return status;
}

static inline void irq_restore(unsigned long status)
{
    __asm__ volatile("csrs sstatus, %0"
                     : : "r"(status & SSTATUS_SIE) : "memory");
}

#endif
#endif
