#include "jogo.h"

void jogo_iniciar(Jogo *jogo, int vida_castelo)
{
    jogo->vida_castelo = vida_castelo;
    jogo->moedas = 300;
    jogo->pontos = 0;
    jogo->fase = 1;
}

void jogo_aplicar_dano(Jogo *jogo, ListaInimigos *lista, int tamanho_caminho)
{
    /* de tras para frente, porque a remocao desloca os elementos */
    for (int i = lista->quantidade - 1; i >= 0; i--) {
        const Inimigo *p = lista->itens + i;
        if (p->passo == tamanho_caminho - 1) {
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
