#ifndef TRAP_H
#define TRAP_H

/* Espelha exatamente o layout salvo na pilha por trap_entry.S (32 * 8 = 256 B) */
struct trap_frame {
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
};

/* Configura stvec para apontar para trap_entry (modo Direct) */
void trap_init(void);

/* Chamado por trap_entry.S a cada exceção ou interrupção em modo S */
void trap_handler(struct trap_frame *tf);

#endif
