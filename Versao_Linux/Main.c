// Main versão para linux
#include "Cobra.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

#define LARGURA 40
#define ALTURA 20

typedef struct {
  int x, y;
  int ativa;
  int movimentosRestantes;
} FrutaEspecial;

// --- Funções de controle do terminal Linux (substituem conio.h) ---
struct termios orig_termios;

void restaurarTerminal() {
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
  printf("\033[?25h"); // Mostra o cursor novamente ao sair
}

void configurarTerminal() {
  tcgetattr(STDIN_FILENO, &orig_termios);
  atexit(
      restaurarTerminal); // Garante que o terminal volte ao normal ao encerrar

  struct termios raw = orig_termios;
  raw.c_lflag &=
      ~(ECHO | ICANON); // Desativa eco da tecla e leitura por linha (Enter)
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
  printf("\033[?25l"); // Esconde o cursor piscando durante o jogo
}

int kbhitLinux() {
  struct termios oldt, newt;
  int ch, oldf;

  tcgetattr(STDIN_FILENO, &oldt);
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);
  oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
  fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

  ch = getchar();

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  fcntl(STDIN_FILENO, F_SETFL, oldf);

  if (ch != EOF) {
    ungetc(ch, stdin);
    return 1;
  }
  return 0;
}
// ------------------------------------------------------------------

void gerarPosicaoLivre(Cobra *c, int *x, int *y) {
  do {
    *x = (rand() % (LARGURA - 2)) + 1;
    *y = (rand() % (ALTURA - 2)) + 1;
  } while (verificarColisao(c, *x, *y));
}

void desenharTabuleiro(Cobra *c, int macaX, int macaY, FrutaEspecial esp,
                       int pontos) {
  // sequencia ANSI para mover o cursosr para o tempo
  printf("\033[H");
  printf("Pontuacao: %d | Cabeca: %s\n", pontos,
         c->cabecaNoInicio ? "INICIO" : "FIM");

  No *cabeca = c->cabecaNoInicio ? c->inicio : c->fim;

  for (int y = 0; y < ALTURA; y++) {
    for (int x = 0; x < LARGURA; x++) {
      if (y == 0 || y == ALTURA - 1 || x == 0 || x == LARGURA - 1) {
        printf("#"); // borda do jogo
      } else if (x == cabeca->x && y == cabeca->y) {
        printf("O"); // cabeca ativa
      } else if (verificarColisao(c, x, y)) {
        printf("o"); // corpo
      } else if (x == macaX && y == macaY) {
        printf("@"); // maca
      } else if (esp.ativa && x == esp.x && y == esp.y) {
        printf("$"); // fruta especial
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  configurarTerminal();
  printf("\033[2J"); // Limpa a tela no Linux (substitui system("cls"))

  Cobra *cobra = criarCobra(LARGURA / 2, ALTURA / 2);
  int macaX, macaY;
  gerarPosicaoLivre(cobra, &macaX, &macaY);

  int pontos = 0;
  int gameOver = 0;
  FrutaEspecial especial = {0, 0, 0, 0};

  while (!gameOver) {
    // leitura do teclado
    if (kbhitLinux()) {
      char tecla = getchar();

      if ((tecla == 'W' || tecla == 'w') && cobra->direcaoY != 1) {
        cobra->direcaoX = 0;
        cobra->direcaoY = -1;
      } else if ((tecla == 'S' || tecla == 's') && cobra->direcaoY != -1) {
        cobra->direcaoX = 0;
        cobra->direcaoY = 1;
      } else if ((tecla == 'D' || tecla == 'd') && cobra->direcaoX != 1) {
        cobra->direcaoX = 1;
        cobra->direcaoY = 0;
      } else if ((tecla == 'A' || tecla == 'a') && cobra->direcaoX != -1) {
        cobra->direcaoX = -1;
        cobra->direcaoY = 0;
      }
    }

    No *cabecaAtual = cobra->cabecaNoInicio ? cobra->inicio : cobra->fim;
    int proxX = cabecaAtual->x + cobra->direcaoX;
    int proxY = cabecaAtual->y + cobra->direcaoY;

    if (proxX <= 0 || proxX >= LARGURA - 1 || proxY <= 0 ||
        proxY >= ALTURA - 1 || verificarColisao(cobra, proxX, proxY)) {
      gameOver = 1;
      break;
    }

    if (cobra->cabecaNoInicio) {
      inserirInicio(cobra, proxX, proxY);
    } else {
      inserirFim(cobra, proxX, proxY);
    }

    if (proxX == macaX && proxY == macaY) {
      pontos += 10;
      gerarPosicaoLivre(cobra, &macaX, &macaY);
    } else {
      if (cobra->cabecaNoInicio) {
        removerFim(cobra);
      } else {
        removerInicio(cobra);
      }
    }

    desenharTabuleiro(cobra, macaX, macaY, especial, pontos);
    usleep(100000);
  }

  printf("Game Over!");
  liberarCobra(cobra);
  return 0;
}