"""Prova de console para QEMU em Linux com prazo por leitura."""
import os
import re
import select
import subprocess
import time


def boot(number):
    command = ["qemu-system-riscv64", "-machine", "virt", "-nographic", "-kernel", "kernel.elf"]
    with subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                          stderr=subprocess.STDOUT) as vm:
        buffer = b""

        def expect(pattern):
            nonlocal buffer
            deadline = time.monotonic() + 12
            while not (match := re.search(pattern, buffer)):
                left = deadline - time.monotonic()
                if left <= 0 or not select.select([vm.stdout], [], [], left)[0]:
                    raise TimeoutError((pattern, buffer[-400:]))
                chunk = os.read(vm.stdout.fileno(), 4096)
                if not chunk:
                    raise RuntimeError(buffer[-400:])
                buffer += chunk
            buffer = buffer[match.end():]
            return match

        def send(data):
            vm.stdin.write(data)
            vm.stdin.flush()

        def ticks():
            send(b"ticks\n")
            value = int(expect(rb"ticks +: (\d+)\r?\n")[1])
            expect(b"ros3> ")
            return value

        try:
            expect(b"ros3> ")
            start = ticks()
            send(b"procs\n")
            for marker in (b"shell", b"proc_a", b"proc_b", b"ros3> ", b"A", b"B"):
                expect(marker)
            if ticks() <= start:
                raise RuntimeError("relógio parado")
            send(b"snake\n")
            expect(b"Sair")
            begin = time.monotonic()
            expect(b"Sair")
            elapsed = time.monotonic() - begin
            print(f"BOOT {number} shell A B ticks procs Snake {elapsed:.3f}s", flush=True)
            if not 0.75 <= elapsed < 2:
                raise RuntimeError("cadência inesperada no Snake")
            send(b"q")
            expect(b"ros3> ")
            send(b"halt\n")
            expect(b"Desligando")
            if vm.wait(timeout=8):
                raise RuntimeError("halt falhou")
        finally:
            if vm.poll() is None:
                vm.kill()


if __name__ == "__main__":
    for number in range(1, 4):
        boot(number)
