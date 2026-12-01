#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>     // _kbhit(), _getch()  -> leitura de teclado sem travar o jogo
#include <windows.h>  // Sleep(), posicao/visibilidade do cursor

typedef struct No{
    int x, y;
    No *prox;
}sNODE;

typedef enum {CIMA, BAIXO, ESQUERDA, DIREITA} Direcao;

sNODE *inserirCabeca(sNODE *cabeca, int x, int y){
    sNODE *novo = (sNODE *) malloc(sizeof(sNODE));

    novo->x = x;
    novo->y = y;
    novo->prox = cabeca;

    return novo;
}

sNODE *removerCauda(sNODE *cabeca){
    if(cabeca->prox == NULL){
        free(cabeca);
        return;
    }

    sNODE *atual = cabeca;
    while(atual->prox-prox != NULL){
        atual = atual->prox; //fica aqui ate chegar no penultimo elemento
    }

    free(atual->prox); //libera a cauda
    atual->prox = NULL; //penutimo vira cauda
    return cabeca;

}

while(cabeca != NULL){
    sNODE *p = cabeca->prox; //guardar antes de liberar
    free(cabeca);

    cabeca = p;
}
int main() {
    sNODE *cobra = NULL;
    
    cobra = inserirCabeca(cobra, 3, 5);
    cobra = inserirCabeca(cobra, 4, 5);

    for(sNODE *p; p->prox != NULL; p = p->prox){
        printf("%d,%d", p->x, p->y);
    }
    cobra = removerCauda(cobra);
    printf("\n");

    
    return 0;
}