#include "Cobra.h"
#include <stdlib.h>

Cobra *criarCobra(int xInicial, int yInicial) {
  Cobra *c = (Cobra *)malloc(sizeof(Cobra));
  c->inicio = NULL;
  c->fim = NULL;
  c->cabecaNoInicio = 1;
  c->direcaoX = 1;
  c->direcaoY = 0;

  // criar cobra inicial com 3 segmentos
  inserirInicio(c, xInicial - 2, yInicial);
  inserirInicio(c, xInicial - 1, yInicial);
  inserirInicio(c, xInicial, yInicial);

  return c;
}

void inserirInicio(Cobra *c, int x, int y) {
  No *novo = (No *)malloc(sizeof(No));
  novo->x = x;
  novo->y = y;
  novo->ant = NULL;
  novo->prox = c->inicio;

  if (c->inicio != NULL) {
    c->inicio->ant = novo;
  } else {
    c->fim = novo;
  }
  c->inicio = novo;
}

void inserirFim(Cobra *c, int x, int y) {
  No *novo = (No *)malloc(sizeof(No));
  novo->x = x;
  novo->y = y;
  novo->prox = NULL;
  novo->ant = c->fim;

  if (c->fim != NULL) {
    c->fim->prox = novo;
  } else {
    c->inicio = novo;
  }
  c->fim = novo;
}

void removerInicio(Cobra *c) {
  if (c->inicio == NULL)
    return;
  No *temp = c->inicio;
  c->inicio = c->inicio->prox;

  if (c->inicio != NULL) {
    c->inicio->ant = NULL;
  } else {
    c->fim = NULL;
  }
  free(temp);
}

void removerFim(Cobra *c) {
  if (c->fim == NULL)
    return;
  No *temp = c->fim;
  c->fim = c->fim->ant;

  if (c->fim != NULL) {
    c->fim->prox = NULL;
  } else {
    c->inicio = NULL;
  }
}

int verificarColisao(Cobra *c, int x, int y) {
  No *atual = c->inicio;

  while (atual != NULL) {
    if (atual->x == x && atual->y == y) {
      return 1;
    }
    atual = atual->prox;
  }
  return 0;
}

void liberarCobra(Cobra *c) {
  No *atual = c->inicio;
  while (atual != NULL) {
    No *proximo = atual->prox;
    free(atual);
    atual = proximo;
  }
  free(c);
}