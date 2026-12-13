#include <stdio.h>
#include <stdlib.h>
#include "mapa.h"
#include "inimigo.h"

int main(void)
{
    Mapa mapa;

    if (!mapa_carregar(&mapa, "mapa.txt")) {
        fprintf(stderr, "Erro ao carregar mapa.txt\n");
        return 1;
    }
    mapa_exibir(&mapa);

    int tamanho;
    Posicao *caminho = mapa_achar_caminho(&mapa, &tamanho);
    if (caminho == NULL) {
        fprintf(stderr, "Caminho invalido no mapa\n");
        mapa_liberar(&mapa);
        return 1;
    }
    /* Demonstracao: entra um inimigo por turno, ate 3 */
    ListaInimigos inimigos;
    inimigos_iniciar(&inimigos);
    int criados = 0;

    do {
        inimigos_avancar(&inimigos, tamanho);
        if (criados < 3) {
            if (!inimigos_inserir(&inimigos, 10)) {
                fprintf(stderr, "Sem memoria\n");
                break;
            }
            criados++;
        }

        /* desenha os inimigos, exibe e restaura o caminho */
        for (int i = 0; i < inimigos.quantidade; i++) {
            Posicao p = caminho[inimigos.itens[i].passo];
            mapa.celulas[p.linha][p.coluna] = 'I';
        }
        printf("\n");
        mapa_exibir(&mapa);
        for (int i = 0; i < tamanho; i++)
            mapa.celulas[caminho[i].linha][caminho[i].coluna] =
                i == 0 ? 'S' : i == tamanho - 1 ? 'C' : '#';

        /* quem chegou ao castelo sai da lista (o dano entra na etapa 3) */
        for (int i = inimigos.quantidade - 1; i >= 0; i--)
            if (inimigos.itens[i].passo == tamanho - 1)
                inimigos_remover(&inimigos, inimigos.itens[i].id);

        printf("Enter para o proximo turno...");
        getchar();
    } while (inimigos.quantidade > 0);

    inimigos_liberar(&inimigos);
    free(caminho);
    mapa_liberar(&mapa);
    return 0;
}
