#include <stdlib.h>
#include "torre.h"

/* simbolo, dano, alcance, custo */
static const Torre MODELOS[] = {
    {{0, 0}, 'A', 3, 2, 100},   /* Arqueiro */
    {{0, 0}, 'K', 8, 1, 200},   /* Canhao */
    {{0, 0}, 'M', 5, 3, 300}    /* Mago */
};

void torres_iniciar(ListaTorres *lista)
{
    lista->itens = NULL;
    lista->quantidade = 0;
}

ResultadoCompra torres_comprar(ListaTorres *lista, Mapa *mapa, Jogo *jogo,
                               char tipo, int linha, int coluna)
{
    const Torre *modelo = NULL;
    for (const Torre *m = MODELOS; m < MODELOS + 3; m++)
        if (m->simbolo == tipo)
            modelo = m;

    if (modelo == NULL)
        return TIPO_INVALIDO;
    if (linha < 0 || linha >= mapa->linhas || coluna < 0 || coluna >= mapa->colunas)
        return FORA_DO_MAPA;
    if (mapa->celulas[linha][coluna] != '.')
        return TERRENO_OCUPADO;
    if (jogo->moedas < modelo->custo)
        return SEM_MOEDAS;

    Torre *tmp = realloc(lista->itens, (lista->quantidade + 1) * sizeof *tmp);
    if (tmp == NULL)
        return SEM_MEMORIA;
    lista->itens = tmp;

    Torre *nova = lista->itens + lista->quantidade++;
    *nova = *modelo;
    nova->pos.linha = linha;
    nova->pos.coluna = coluna;

    mapa->celulas[linha][coluna] = tipo;
    jogo->moedas -= modelo->custo;
    return COMPRA_OK;
}

void torres_liberar(ListaTorres *lista)
{
    free(lista->itens);
    torres_iniciar(lista);
}
