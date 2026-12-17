CROSS   = riscv64-unknown-elf-
CC      = $(CROSS)gcc
OBJDUMP = $(CROSS)objdump

CFLAGS  = -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany \
          -ffreestanding -nostdlib -O0 -g -Wall -Wextra
LDFLAGS = -T linker.ld -nostdlib

OBJS = boot.o main.o uart.o printf.o sbi.o sbi_call.o trap.o trap_entry.o timer.o snake.o proc.o

all: kernel.elf

kernel.elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJS)

main.o: uart.h printf.h sbi.h trap.h timer.h snake.h proc.h
trap.o: trap.h printf.h timer.h proc.h uart.h
trap_entry.o: trap.h
snake.o: snake.h uart.h timer.h printf.h
uart.o: uart.h trap.h
printf.o: printf.h uart.h
sbi.o: sbi.h
timer.o: timer.h sbi.h trap.h uart.h
proc.o: proc.h trap.h timer.h uart.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.S
	$(CC) $(CFLAGS) -c $< -o $@

# Sem -bios none: o QEMU inicia o OpenSBI em modo M (0x80000000),
# que prepara o hardware e salta para o nosso kernel em modo S (0x80200000).
QEMU = qemu-system-riscv64 -machine virt -nographic -kernel kernel.elf

# Para sair do QEMU: Ctrl-A depois X
run: kernel.elf
	$(QEMU)

# Espera o GDB na porta 1234; em outro terminal: ./dev make gdb
debug: kernel.elf
	$(QEMU) -gdb tcp:127.0.0.1:1234 -S

gdb:
	gdb-multiarch kernel.elf -ex "target remote 127.0.0.1:1234"

disasm: kernel.elf
	$(OBJDUMP) -d kernel.elf

clean:
	rm -f *.o kernel.elf

test: kernel.elf
	python3 tests/serial.py

.PHONY: test all run debug gdb disasm clean
