#ifndef INIMIGO_H
#define INIMIGO_H
#include "tipos.h"

typedef struct {
    Inimigo *itens;          /* vetor dinamico */
    int quantidade, capacidade;
    int proximo_id;
} ListaInimigos;

void inimigos_iniciar(ListaInimigos *lista);
int inimigos_inserir(ListaInimigos *lista, int vida, int rota); /* 1 = ok, 0 = sem memoria */
Inimigo *inimigos_buscar(const ListaInimigos *lista, int id);  /* NULL se nao achar */
int inimigos_remover(ListaInimigos *lista, int id);        /* 1 = removido */
void inimigos_avancar(ListaInimigos *lista, const Rota *rotas);
void inimigos_liberar(ListaInimigos *lista);

#endif
