#include "snake.h"
#include "uart.h"
#include "timer.h"
#include "printf.h"

#define WIDTH 40
#define HEIGHT 10
#define CAPACITY (WIDTH * HEIGHT)
#define START_LENGTH 5

#define MOVE_INTERVAL TIMER_FREQ
#define SNAKE_ANSI 1

#define LCG_A 1664525U
#define LCG_C 1013904223U

// Tipos de dados

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    UP,
    RIGHT,
    DOWN,
    LEFT
} Direction;

typedef enum {
    PLAYING,
    HIT_WALL,
    HIT_BODY,
    WON
} Result;

// Variaveis do jogo

static Position body[CAPACITY];
static Position food;
static int length;
static unsigned int score;
static unsigned int rng;
static Direction direction;

static int same_position(Position a, Position b) // verifica colisão com 
{
    return a.x == b.x && a.y == b.y;
}

static int occupied(Position p, int count) // verifica se determinada Posição esta ocupada
{
    for (int i = 0; i < count; i++) {
        if (same_position(p, body[i]))
            return 1;
    }

    return 0;
}

static unsigned int random_next(void)
{
    rng = LCG_A * rng + LCG_C;

    return rng;
}

static void spawn_food(void)
{
    if (length == CAPACITY)
        return;

    unsigned int position = random_next() % CAPACITY;

    for (int i = 0; i < CAPACITY; i++) {

        food.x = position % WIDTH;
        food.y = position / WIDTH;

        if (!occupied(food, length))
            return;

        position = (position + 1) % CAPACITY;
    }
}

static int valid_position(Position p)
{
    return p.x >= 0 && p.x < WIDTH &&
           p.y >= 0 && p.y < HEIGHT;
}

static void init_game(void)
{
    rng = (unsigned int)timer_ticks();

    length = START_LENGTH;

    score = 0;

    direction = RIGHT;

    for (int i = 0; i < length; i++) {

        body[i].x = WIDTH / 2 - i;
        body[i].y = HEIGHT / 2;
    }

    spawn_food();
}

static int read_direction(int key, Direction *next)
{
    Direction candidate;

    switch (key) {

        case 'w':
        case 'W':
            candidate = UP;
            break;

        case 'd':
        case 'D':
            candidate = RIGHT;
            break;

        case 's':
        case 'S':
            candidate = DOWN;
            break;

        case 'a':
        case 'A':
            candidate = LEFT;
            break;

        default:
            return 0;
    }

    // Ignora quando for na mesma direção
    if (candidate == direction) return 0;

    // Impede que a cobra se mate
    if ((candidate + 2) % 4 == direction) return 0;

    *next = candidate;

    return 1;
}

static Result move_snake(void)
{
    Position head = body[0];

    // Calcula a proxima posicao da cabeca.
    switch (direction) {
        case UP:
            head.y--;
            break;

        case RIGHT:
            head.x++;
            break;

        case DOWN:
            head.y++;
            break;

        case LEFT:
            head.x--;
            break;
    }

    // Colisao com parede ou area invalida.
    if (!valid_position(head))
        return HIT_WALL;

    // Verifica se encontrou comida.
    int eating = same_position(head, food);

    // Verifica colisao com o proprio corpo.
    if (occupied(head, length - !eating))
        return HIT_BODY;

    // Cresce caso tenha comido.
    if (eating) {
        length++;
        score++;
    }

    // Desloca o corpo.
    for (int i = length - 1; i > 0; i--) {
        body[i] = body[i - 1];
    }

    // Atualiza a cabeca.
    body[0] = head;

    // Verifica se venceu.
    if (length == CAPACITY)
        return WON;

    // Gera uma nova comida.
    if (eating)
        spawn_food();

    return PLAYING;
}

static void print_score(void)
{
    if (score < 100)
        uart_putc('0');

    if (score < 10)
        uart_putc('0');

    kprintf("%u", score);
}

static void border(void) // borda de cima e de baixo
{
    uart_putc('+');

    for (int x = 0; x < WIDTH; x++) {
        uart_putc('-');
    }

    uart_puts("+\n");
}

static void render(void)
{
    static const char heads[] = "^>v<";

    char board[HEIGHT][WIDTH];

    // Preenche o tabuleiro com espacos.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = ' ';
        }
    }

    // Coloca a comida no tabuleiro.
    if (length < CAPACITY) {
        board[food.y][food.x] = '*';
    }

    // Coloca os segmentos do corpo.
    for (int i = 1; i < length; i++) {
        board[body[i].y][body[i].x] = 'o';
    }

    // Coloca a cabeca.
    board[body[0].y][body[0].x] = heads[direction];

#if SNAKE_ANSI
    // Reposiciona o cursor no inicio da tela.
    uart_puts("\033[H\033[2K");
#endif

    // Imprime o cabecalho.
    uart_puts("SNAKE  Pontos:");

    print_score();

    kprintf("  Ticks:%us  [Q] Sair\n",
            (unsigned int)timer_ticks());

    // Borda superior.
    border();

    // Imprime o tabuleiro.
    for (int y = 0; y < HEIGHT; y++) {

        uart_putc('|');

        for (int x = 0; x < WIDTH; x++) {
            uart_putc(board[y][x]);
        }

        uart_puts("|\n");
    }   

    // Borda inferior.
    border();

    uart_puts("[W/A/S/D] Mover\n");
}

static void discard_for(unsigned long duration)
{
    unsigned long start = timer_now();

    while (timer_now() - start < duration) {
        (void)uart_try_getc();
    }
}

static void finish_game(Result result)
{
    uart_puts("\n");

    if (result == WON) {

        uart_puts("VOCE VENCEU!\n");
        uart_puts("Tabuleiro completo.\n");

    } else {

        uart_puts("GAME OVER\n");

        if (result == HIT_WALL) {
            uart_puts("Colisao com parede ou area invalida!\n");
        } else {
            uart_puts("Voce bateu no proprio corpo!\n");
        }
    }

    uart_puts("Pontuacao final: ");

    print_score();

    uart_putc('\n');

    // Contagem regressiva.
    for (int seconds = 5; seconds > 0; seconds--) {

        kprintf("Voltando ao terminal em %d s...\r",
                seconds);

        discard_for(TIMER_FREQ);
    }

    uart_putc('\n');
}

void snake_run(void)
{
    init_game();

#if SNAKE_ANSI
    uart_puts("\033[2J\033[H\033[?25l");
#endif

    render();

    Result result = PLAYING;
    int quit = 0;

    Direction next = direction;
    int turned = 0;

    unsigned long last_move = timer_now();

    while (!quit && result == PLAYING) {

        int key = uart_try_getc();

        // Verifica se deseja sair.
        if (key == 'q' || key == 'Q') {
            quit = 1;
            break;
        }

        // Permite uma mudanca de direcao por movimento.
        if (!turned && read_direction(key, &next)) {
            turned = 1;
        }

        // Verifica se passou um segundo.
        unsigned long now = timer_now();

        if (now - last_move >= MOVE_INTERVAL) {

            last_move = now;

            direction = next;

            result = move_snake();

            turned = 0;

            if (result == PLAYING || result == WON) {
                render();
            }
        }
    }

    if (!quit) {
        finish_game(result);
    } else {
        uart_puts("\nSaindo do Snake...\n");
    }

    // Descarta caracteres pendentes.
    while (uart_try_getc() != -1)
        ;

#if SNAKE_ANSI
    uart_puts("\033[?25h");
#endif
}
