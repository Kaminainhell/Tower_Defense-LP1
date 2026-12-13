#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "mapa.h"
#include "inimigo.h"
#include "torre.h"
#include "jogo.h"
#include "ranking.h"

#define VIDA_CASTELO 100

/* desenha os inimigos, exibe o mapa e restaura o caminho */
static void exibir_turno(Mapa *mapa, const ListaInimigos *inimigos,
                         const Posicao *caminho, int tamanho)
{
    for (int i = 0; i < inimigos->quantidade; i++) {
        Posicao p = caminho[inimigos->itens[i].passo];
        mapa->celulas[p.linha][p.coluna] = 'I';
    }
    printf("\n");
    mapa_exibir(mapa);
    for (int i = 0; i < tamanho; i++)
        mapa->celulas[caminho[i].linha][caminho[i].coluna] =
            i == 0 ? 'S' : i == tamanho - 1 ? 'C' : '#';
    for (int i = 0; i < inimigos->quantidade; i++)
        printf("  inimigo %d: vida %d\n",
               inimigos->itens[i].id, inimigos->itens[i].vida);
}

/* compra quantas torres o jogador quiser antes de passar o turno */
static void menu_compra(ListaTorres *torres, Mapa *mapa, Jogo *jogo)
{
    const char *mensagens[] = {
        "Torre construida!", "Tipo invalido.", "Fora do mapa.",
        "Terreno ocupado.", "Moedas insuficientes.", "Sem memoria."
    };
    char entrada[64];

    for (;;) {
        printf("Moedas: %d | A=100  K=200  M=300\n", jogo->moedas);
        printf("Comprar (ex.: A 0 2) ou Enter para continuar: ");
        if (fgets(entrada, sizeof entrada, stdin) == NULL || entrada[0] == '\n')
            return;
        if (strchr(entrada, '\n') == NULL) {    /* descarta o excesso */
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }

        char tipo;
        int linha, coluna;
        if (sscanf(entrada, " %c %d %d", &tipo, &linha, &coluna) != 3) {
            printf("Entrada invalida.\n");
            continue;
        }
        ResultadoCompra r = torres_comprar(torres, mapa, jogo,
                                           (char)toupper((unsigned char)tipo),
                                           linha, coluna);
        printf("%s\n", mensagens[r]);
        if (r == COMPRA_OK)
            mapa_exibir(mapa);
    }
}

/* pede o nome, grava a pontuacao e mostra as melhores */
static void registrar_ranking(int pontos)
{
    Ranking ranking;
    char nome[TAM_NOME];

    if (!ranking_carregar(&ranking, "ranking.txt")) {
        fprintf(stderr, "Erro ao carregar ranking.txt\n");
        return;
    }

    printf("Seu nome: ");
    if (fgets(nome, sizeof nome, stdin) == NULL)
        nome[0] = '\0';
    if (strchr(nome, '\n') == NULL) {       /* descarta o excesso digitado */
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    nome[strcspn(nome, "\r\n")] = '\0';
    if (nome[0] == '\0')
        strcpy(nome, "Anonimo");

    if (!ranking_inserir(&ranking, nome, pontos))
        fprintf(stderr, "Sem memoria\n");
    else if (!ranking_salvar(&ranking, "ranking.txt"))
        fprintf(stderr, "Erro ao gravar ranking.txt\n");

    ranking_exibir(&ranking, 10);
    ranking_liberar(&ranking);
}

int main(void)
{
    Mapa mapa;
    if (!mapa_carregar(&mapa, "mapa.txt")) {
        fprintf(stderr, "Erro ao carregar mapa.txt\n");
        return 1;
    }

    int tamanho;
    Posicao *caminho = mapa_achar_caminho(&mapa, &tamanho);
    if (caminho == NULL) {
        fprintf(stderr, "Caminho invalido no mapa\n");
        mapa_liberar(&mapa);
        return 1;
    }

    Jogo jogo;
    ListaInimigos inimigos;
    ListaTorres torres;
    jogo_iniciar(&jogo, VIDA_CASTELO);
    inimigos_iniciar(&inimigos);
    torres_iniciar(&torres);
    mapa_exibir(&mapa);

    int erro = 0;
    while (!jogo_acabou(&jogo) && !erro) {
        int restantes = jogo_inimigos_da_fase(jogo.fase);
        printf("\n===== FASE %d: %d inimigos com %d de vida =====\n",
               jogo.fase, restantes, jogo_vida_inimigo(jogo.fase));
        menu_compra(&torres, &mapa, &jogo);

        while ((restantes > 0 || inimigos.quantidade > 0) && !jogo_acabou(&jogo)) {
            inimigos_avancar(&inimigos, tamanho);
            if (restantes > 0) {
                if (!inimigos_inserir(&inimigos, jogo_vida_inimigo(jogo.fase))) {
                    fprintf(stderr, "Sem memoria\n");
                    erro = 1;
                    break;
                }
                restantes--;
            }
            exibir_turno(&mapa, &inimigos, caminho, tamanho);
            jogo_combate(&jogo, &torres, &inimigos, caminho);
            jogo_aplicar_dano(&jogo, &inimigos, tamanho);
            printf("Castelo: %d | Pontos: %d\n", jogo.vida_castelo, jogo.pontos);
            if (!jogo_acabou(&jogo))
                menu_compra(&torres, &mapa, &jogo);
        }
        if (!jogo_acabou(&jogo))
            jogo.fase++;
    }

    if (jogo_acabou(&jogo)) {
        printf("\nFim de jogo na fase %d. Pontuacao: %d\n", jogo.fase, jogo.pontos);
        registrar_ranking(jogo.pontos);
    }

    inimigos_liberar(&inimigos);
    torres_liberar(&torres);
    free(caminho);
    mapa_liberar(&mapa);
    return erro;
}
