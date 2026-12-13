#ifndef TORRE_H
#define TORRE_H
#include "tipos.h"

typedef struct {
    Torre *itens;            /* vetor dinamico */
    int quantidade;
} ListaTorres;

typedef enum {
    COMPRA_OK, TIPO_INVALIDO, FORA_DO_MAPA, TERRENO_OCUPADO,
    SEM_MOEDAS, SEM_MEMORIA
} ResultadoCompra;

void torres_iniciar(ListaTorres *lista);
ResultadoCompra torres_comprar(ListaTorres *lista, Mapa *mapa, Jogo *jogo,
                               char tipo, int linha, int coluna);
void torres_liberar(ListaTorres *lista);

#endif
