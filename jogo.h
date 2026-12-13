#ifndef JOGO_H
#define JOGO_H
#include "tipos.h"
#include "inimigo.h"
#include "torre.h"

void jogo_iniciar(Jogo *jogo, int vida_castelo);
/* Inimigos no fim do caminho causam dano igual a vida restante e saem da lista */
void jogo_aplicar_dano(Jogo *jogo, ListaInimigos *lista, int tamanho_caminho);
int jogo_acabou(const Jogo *jogo);
int jogo_inimigos_da_fase(int fase);
int jogo_vida_inimigo(int fase);
/* Cada torre ataca uma vez o inimigo mais avancado dentro do alcance */
void jogo_combate(Jogo *jogo, const ListaTorres *torres, ListaInimigos *lista,
                  const Posicao *caminho);

#endif
