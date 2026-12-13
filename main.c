#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "mapa.h"
#include "inimigo.h"
#include "jogo.h"
#include "torre.h"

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
    Jogo jogo;
    jogo_iniciar(&jogo, 25);
    ListaTorres torres;
    torres_iniciar(&torres);
    const char *mensagens[] = {
        "Torre construida!", "Tipo invalido.", "Fora do mapa.",
        "Terreno ocupado.", "Moedas insuficientes.", "Sem memoria."
    };
    char entrada[64];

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

        jogo_combate(&jogo, &torres, &inimigos, caminho);
        jogo_aplicar_dano(&jogo, &inimigos, tamanho);
        printf("Vida do castelo: %d | Pontos: %d\n", jogo.vida_castelo, jogo.pontos);
        for (int i = 0; i < inimigos.quantidade; i++)
            printf("  inimigo %d: vida %d\n", inimigos.itens[i].id, inimigos.itens[i].vida);

        /* compra quantas torres quiser antes de passar o turno */
        while (!jogo_acabou(&jogo)) {
            printf("Moedas: %d | A=100  K=200  M=300\n", jogo.moedas);
            printf("Comprar (ex.: A 0 2) ou Enter para continuar: ");
            if (fgets(entrada, sizeof entrada, stdin) == NULL || entrada[0] == '\n')
                break;

            char tipo;
            int linha, coluna;
            if (sscanf(entrada, " %c %d %d", &tipo, &linha, &coluna) != 3) {
                printf("Entrada invalida.\n");
                continue;
            }
            ResultadoCompra r = torres_comprar(&torres, &mapa, &jogo,
                                               (char)toupper((unsigned char)tipo),
                                               linha, coluna);
            printf("%s\n", mensagens[r]);
            if (r == COMPRA_OK)
                mapa_exibir(&mapa);
        }
    } while (inimigos.quantidade > 0 && !jogo_acabou(&jogo));

    if (jogo_acabou(&jogo))
        printf("\nFim de jogo: o castelo caiu.\n");

    inimigos_liberar(&inimigos);
    torres_liberar(&torres);
    free(caminho);
    mapa_liberar(&mapa);
    return 0;
}
