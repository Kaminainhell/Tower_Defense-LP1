#ifndef MAPA_H
#define MAPA_H
#include "tipos.h"

/* Retorna 1 em caso de sucesso e 0 em caso de erro */
int mapa_carregar(Mapa *mapa, const char *arquivo);
void mapa_exibir(const Mapa *mapa);
void mapa_liberar(Mapa *mapa);

/* Devolve o vetor de posicoes de S ate C (liberar com free) ou NULL se invalido */
Posicao *mapa_achar_caminho(const Mapa *mapa, int *tamanho);

#endif
