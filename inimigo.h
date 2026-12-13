#ifndef INIMIGO_H
#define INIMIGO_H
#include "tipos.h"

typedef struct {
    Inimigo *itens;          /* vetor dinamico */
    int quantidade, capacidade;
    int proximo_id;
} ListaInimigos;

void inimigos_iniciar(ListaInimigos *lista);
int inimigos_inserir(ListaInimigos *lista, int vida);      /* 1 = ok, 0 = sem memoria */
Inimigo *inimigos_buscar(const ListaInimigos *lista, int id);  /* NULL se nao achar */
int inimigos_remover(ListaInimigos *lista, int id);        /* 1 = removido */
void inimigos_avancar(ListaInimigos *lista, int tamanho_caminho);
void inimigos_liberar(ListaInimigos *lista);

#endif
