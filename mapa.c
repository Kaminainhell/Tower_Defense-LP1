#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mapa.h"

/* Formato: primeira linha "linhas colunas", depois o desenho do mapa */
int mapa_carregar(Mapa *mapa, const char *arquivo)
{
    char buffer[256];
    int i;
    FILE *f = fopen(arquivo, "r");

    mapa->celulas = NULL;
    mapa->linhas = mapa->colunas = 0;
    if (f == NULL)
        return 0;

    if (fgets(buffer, sizeof buffer, f) == NULL ||
        sscanf(buffer, "%d %d", &mapa->linhas, &mapa->colunas) != 2 ||
        mapa->linhas <= 0 || mapa->colunas <= 0 || mapa->colunas > 200) {
        fclose(f);
        return 0;
    }

    /* calloc deixa os ponteiros em NULL, o que permite liberar apos falha */
    mapa->celulas = calloc(mapa->linhas, sizeof *mapa->celulas);
    if (mapa->celulas == NULL) {
        fclose(f);
        return 0;
    }

    for (i = 0; i < mapa->linhas; i++) {
        char **linha = mapa->celulas + i;
        *linha = malloc(mapa->colunas + 1);
        if (*linha == NULL || fgets(buffer, sizeof buffer, f) == NULL)
            break;
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if ((int)strlen(buffer) != mapa->colunas)
            break;
        strcpy(*linha, buffer);
    }
    fclose(f);

    if (i < mapa->linhas) {
        mapa_liberar(mapa);
        return 0;
    }
    return 1;
}

/* codigo de cor ANSI de cada simbolo */
static const char *cor(char simbolo)
{
    switch (simbolo) {
    case 'C':                     return "\033[1;33m";  /* amarelo */
    case 'I':                     return "\033[1;31m";  /* vermelho */
    case 'A': case 'K': case 'M': return "\033[1;34m";  /* azul */
    case 'S':                     return "\033[1;35m";  /* magenta */
    case '#':                     return "\033[37m";    /* cinza */
    default:                      return "\033[32m";    /* verde */
    }
}

void mapa_exibir(const Mapa *mapa)
{
    printf("   ");
    for (int j = 0; j < mapa->colunas; j++)
        printf("%3d", j);
    printf("\n");
    for (int i = 0; i < mapa->linhas; i++) {
        printf("%2d ", i);
        for (const char *c = *(mapa->celulas + i); *c != '\0'; c++)
            printf("  %s%c\033[0m", cor(*c), *c);
        printf("\n");
    }
}

void mapa_liberar(Mapa *mapa)
{
    if (mapa->celulas != NULL) {
        for (int i = 0; i < mapa->linhas; i++)
            free(mapa->celulas[i]);
        free(mapa->celulas);
    }
    mapa->celulas = NULL;
    mapa->linhas = mapa->colunas = 0;
}

Posicao *mapa_achar_caminho(const Mapa *mapa, int entrada, int *tamanho)
{
    const int dl[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    int total = mapa->linhas * mapa->colunas;
    Posicao atual = {-1, -1}, anterior = {-1, -1};

    *tamanho = 0;

    /* 1. Procura a entrada S de numero "entrada" (comeca em 0) */
    for (int i = 0; i < mapa->linhas; i++)
        for (int j = 0; j < mapa->colunas; j++)
            if (mapa->celulas[i][j] == 'S' && entrada-- == 0) {
                atual.linha = i;
                atual.coluna = j;
            }
    if (atual.linha < 0)
        return NULL;

    /* O caminho nunca tem mais posicoes do que o mapa */
    Posicao *caminho = malloc(total * sizeof *caminho);
    if (caminho == NULL)
        return NULL;

    Posicao *p = caminho;           /* ponteiro que percorre o vetor */
    *p++ = atual;

    /* 2. Anda casa por casa ate o castelo */
    while (mapa->celulas[atual.linha][atual.coluna] != 'C') {
        Posicao prox = {-1, -1};
        int opcoes = 0;

        for (int d = 0; d < 4; d++) {
            int l = atual.linha + dl[d];
            int c = atual.coluna + dc[d];

            if (l < 0 || l >= mapa->linhas || c < 0 || c >= mapa->colunas)
                continue;                       /* fora do mapa */
            if (l == anterior.linha && c == anterior.coluna)
                continue;                       /* nao volta */
            if (mapa->celulas[l][c] == 'C') {   /* castelo tem prioridade */
                prox.linha = l;
                prox.coluna = c;
                opcoes = 1;
                break;
            }
            if (mapa->celulas[l][c] == '#') {
                prox.linha = l;
                prox.coluna = c;
                opcoes++;
            }
        }

        /* sem saida, bifurcacao ou ciclo: mapa invalido */
        if (opcoes != 1 || p - caminho >= total) {
            free(caminho);
            return NULL;
        }
        anterior = atual;
        atual = prox;
        *p++ = atual;
    }

    *tamanho = (int)(p - caminho);
    return caminho;
}

int mapa_carregar_rotas(const Mapa *mapa, Rota *rotas)
{
    int entradas = 0;
    for (int i = 0; i < mapa->linhas; i++)
        for (const char *c = mapa->celulas[i]; *c != '\0'; c++)
            if (*c == 'S')
                entradas++;
    if (entradas == 0 || entradas > MAX_ROTAS)
        return 0;

    for (int i = 0; i < entradas; i++) {
        Rota *r = rotas + i;
        r->casas = mapa_achar_caminho(mapa, i, &r->tamanho);
        if (r->casas == NULL) {
            mapa_liberar_rotas(rotas, i);
            return 0;
        }
    }
    return entradas;
}

void mapa_liberar_rotas(Rota *rotas, int quantidade)
{
    for (Rota *r = rotas; r < rotas + quantidade; r++)
        free(r->casas);
}
