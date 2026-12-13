#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ranking.h"

/* ordem decrescente de pontos */
static int comparar(const void *a, const void *b)
{
    const Registro *x = a, *y = b;
    return (y->pontos > x->pontos) - (y->pontos < x->pontos);
}

int ranking_inserir(Ranking *r, const char *nome, int pontos)
{
    Registro *tmp = realloc(r->itens, (r->quantidade + 1) * sizeof *tmp);
    if (tmp == NULL)
        return 0;
    r->itens = tmp;

    Registro *novo = r->itens + r->quantidade++;
    snprintf(novo->nome, TAM_NOME, "%s", nome);
    novo->pontos = pontos;
    qsort(r->itens, r->quantidade, sizeof *r->itens, comparar);
    return 1;
}

/* Formato de cada linha: pontos;nome */
int ranking_carregar(Ranking *r, const char *arquivo)
{
    char linha[128], nome[TAM_NOME];
    int pontos;

    r->itens = NULL;
    r->quantidade = 0;

    FILE *f = fopen(arquivo, "r");
    if (f == NULL)
        return errno == ENOENT;

    while (fgets(linha, sizeof linha, f) != NULL) {
        if (sscanf(linha, "%d;%31[^\r\n]", &pontos, nome) != 2)
            continue;                    /* ignora linha mal formada */
        if (!ranking_inserir(r, nome, pontos)) {
            fclose(f);
            ranking_liberar(r);
            return 0;
        }
    }
    int ok = !ferror(f);
    fclose(f);
    if (!ok)
        ranking_liberar(r);
    return ok;
}

int ranking_salvar(const Ranking *r, const char *arquivo)
{
    FILE *f = fopen(arquivo, "w");
    if (f == NULL)
        return 0;

    int ok = 1;
    for (const Registro *p = r->itens; p < r->itens + r->quantidade; p++)
        if (fprintf(f, "%d;%s\n", p->pontos, p->nome) < 0)
            ok = 0;
    if (fclose(f) != 0)
        ok = 0;
    return ok;
}

void ranking_exibir(const Ranking *r, int maximo)
{
    printf("\n===== RANKING =====\n");
    for (int i = 0; i < r->quantidade && i < maximo; i++)
        printf("%2d. %-31s %d\n", i + 1, r->itens[i].nome, r->itens[i].pontos);
}

void ranking_liberar(Ranking *r)
{
    free(r->itens);
    r->itens = NULL;
    r->quantidade = 0;
}
