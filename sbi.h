#ifndef SBI_H
#define SBI_H

/* Extensão Base do SBI (0x10) */
#define SBI_EXT_BASE          0x10
#define SBI_FID_GET_SPEC_VER  0
#define SBI_FID_GET_IMPL_ID   1

/* Extensão System Reset ("SRST" em ASCII) */
#define SBI_EXT_SRST          0x53525354
#define SBI_FID_SRST_RESET    0
#define SBI_SRST_SHUTDOWN     0
#define SBI_SRST_COLD_REBOOT  1
#define SBI_SRST_REASON_NONE  0

/*
 * Envelope para retornar o par (error, value) em C: na ABI RISC-V 64 bits,
 * structs de até 16 bytes voltam direto nos registradores a0 e a1.
 */
struct sbiret {
    long error; //a0
    long value; //a1
};

/* Extensão Timer ("TIME" em ASCII) */
#define SBI_EXT_TIME          0x54494D45
#define SBI_FID_SET_TIMER     0

/* Executa chamada SBI (ecall): a7=ext, a6=fid, a0=arg0, a1=arg1 */
struct sbiret sbi_call(long ext, long fid, long arg0, long arg1);

/* Extensão Base (0x10): versão da especificação SBI e ID do firmware */
long sbi_get_spec_version(void);
long sbi_get_impl_id(void);

/* Extensão SRST (0x53525354): desliga ou reinicia a máquina via firmware */
void sbi_shutdown(void);
void sbi_reboot(void);

/* Extensão TIME (0x54494D45): agenda a próxima interrupção de timer */
void sbi_set_timer(unsigned long stime_value);

#endif
