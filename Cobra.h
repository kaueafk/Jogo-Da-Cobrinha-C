#ifndef COBRA_H
#define COBRA_H

typedef struct No{
    int x, y;
    struct No *ant;
    struct No *prox;
}No;

typedef struct{
    No *inicio;
    No *fim;
    int cabecaNoInicio;
    int direcaoX;
    int direcaoY;
}Cobra;

Cobra* criarCobra(int xInicial, int yInicial);
void inserirInicio(Cobra *c, int x, int y);
void inserirFim(Cobra *c, int x, int y);
void removerInicio(Cobra *c);
void removerFim(Cobra *c);
int verificarColisaoCorpo(Cobra *c, int x, int y);
void liberarCobra(Cobra *c);

#endif