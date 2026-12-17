# ros3 em RV64

Kernel didático em C e Assembly para um hart de QEMU virt. O OpenSBI inicia em M e entrega o controle ao kernel em S no endereço 0x80200000. O shell e duas tarefas compartilham o mesmo espaço de memória.

## Execução em Linux

Com Docker ou Podman, execute `./dev make run` ou `ENGINE=podman ./dev make run`. Para atualizar uma imagem local, rode `docker build -t ros3-dev .`. Sem contêiner, instale as ferramentas do Dockerfile e use `make run`. Saia com Ctrl+A seguido de X ou digite halt. O comando `make test` usa Python 3 para iniciar três máquinas independentes, conferir o console e encerrar cada uma por SBI.

Experimente help, info, ticks, procs e snake. No jogo use WASD e Q. Fora dele, A e B indicam progresso das tarefas, e o ponto marca o relógio. Para depurar use `./dev make debug` e em outro terminal `./dev make gdb`. O servidor escuta apenas em loopback no mesmo contêiner.

## Interrupções e escalonamento

```mermaid
flowchart TD
  A[Trap em S] --> B[Salvar registradores e CSRs na pilha atual]
  B --> C{Causa}
  C -->|Timer| D[Rearmar SBI e escolher próximo frame]
  C -->|UART| E[Enfileirar bytes e manter frame]
  D --> F[Restaurar sepc, sstatus e registradores]
  E --> F
  F --> G[sret]
```

A estrutura de 272 bytes preserva o alinhamento de 16 bytes. O código C confere offsets em compilação. O assembly restaura sp por último e mantém SIE desligado até sret. Os frames iniciais de A e B usam SPP e SPIE. A rotação é shell, A, B e shell. Não há isolamento de memória entre essas tarefas.

## Cadência do Snake

O primeiro teste serial obteve 3,003 s entre os dois primeiros desenhos em cada um dos três boots. Com três tarefas e uma fatia de um segundo, o shell só recuperava a CPU a cada três segundos. Durante o jogo o timer usa fatias de 20 ms. O relógio em segundos deriva do contador de hardware. Ao sair, a fatia volta a um segundo. O teste aceita entre 0,75 s e menos de 2 s de tempo de parede para tolerar variações do host.
