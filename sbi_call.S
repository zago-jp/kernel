    .section .text
    .globl sbi_call
# struct sbiret sbi_call(long ext, long fid, long arg0, long arg1)
#   Entrada (ABI C): a0=ext, a1=fid, a2=arg0, a3=arg1
#   Contrato SBI:    a7=ext, a6=fid, a0=arg0, a1=arg1
#   Retorno (ambos): a0=error, a1=value
sbi_call:
    mv      a7, a0      # extensão (EID)
    mv      a6, a1      # função (FID)
    mv      a0, a2      # arg0
    mv      a1, a3      # arg1
    ecall
    ret                 # a0 (error) e a1 (value) já estão no lugar certo
