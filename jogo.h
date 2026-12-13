#ifndef JOGO_H
#define JOGO_H
#include "tipos.h"
#include "inimigo.h"

void jogo_iniciar(Jogo *jogo, int vida_castelo);
/* Inimigos no fim do caminho causam dano igual a vida restante e saem da lista */
void jogo_aplicar_dano(Jogo *jogo, ListaInimigos *lista, int tamanho_caminho);
int jogo_acabou(const Jogo *jogo);

#endif
