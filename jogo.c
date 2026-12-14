#include <stdlib.h>
#include "jogo.h"

void jogo_iniciar(Jogo *jogo, int vida_castelo)
{
    jogo->vida_castelo = vida_castelo;
    jogo->moedas = 300;
    jogo->pontos = 0;
    jogo->fase = 1;
}

void jogo_aplicar_dano(Jogo *jogo, ListaInimigos *lista, const Rota *rotas)
{
    /* de tras para frente, porque a remocao desloca os elementos */
    for (int i = lista->quantidade - 1; i >= 0; i--) {
        const Inimigo *p = lista->itens + i;
        if (p->passo == rotas[p->rota].tamanho - 1) {
            jogo->vida_castelo -= p->vida;
            inimigos_remover(lista, p->id);
        }
    }
    if (jogo->vida_castelo < 0)
        jogo->vida_castelo = 0;
}

int jogo_acabou(const Jogo *jogo)
{
    return jogo->vida_castelo <= 0;
}

void jogo_combate(Jogo *jogo, const ListaTorres *torres, ListaInimigos *lista,
                  const Rota *rotas)
{
    for (const Torre *t = torres->itens; t < torres->itens + torres->quantidade; t++) {
        Inimigo *alvo = NULL;

        for (int i = 0; i < lista->quantidade; i++) {
            Inimigo *p = lista->itens + i;
            Posicao pos = rotas[p->rota].casas[p->passo];

            /* alcance em casas, contando as diagonais */
            if (abs(pos.linha - t->pos.linha) <= t->alcance &&
                abs(pos.coluna - t->pos.coluna) <= t->alcance &&
                (alvo == NULL || rotas[p->rota].tamanho - p->passo <
                                 rotas[alvo->rota].tamanho - alvo->passo))
                alvo = p;
        }

        if (alvo == NULL)
            continue;
        alvo->vida -= t->dano;
        if (alvo->vida <= 0) {
            jogo->pontos += 1;
            jogo->moedas += 100;
            inimigos_remover(lista, alvo->id);
        }
    }
}

int jogo_inimigos_da_fase(int fase)
{
    return 2 + fase;
}

int jogo_vida_inimigo(int fase)
{
    return 10 + 5 * (fase - 1);
}
