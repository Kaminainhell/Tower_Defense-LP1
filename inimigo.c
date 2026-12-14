#include <stdlib.h>
#include "inimigo.h"

void inimigos_iniciar(ListaInimigos *lista)
{
    lista->itens = NULL;
    lista->quantidade = lista->capacidade = 0;
    lista->proximo_id = 1;
}

int inimigos_inserir(ListaInimigos *lista, int vida, int rota)
{
    if (lista->quantidade == lista->capacidade) {
        int nova = lista->capacidade == 0 ? 4 : lista->capacidade * 2;
        /* usa um temporario para nao perder o vetor se o realloc falhar */
        Inimigo *tmp = realloc(lista->itens, nova * sizeof *tmp);
        if (tmp == NULL)
            return 0;
        lista->itens = tmp;
        lista->capacidade = nova;
    }
    Inimigo *novo = lista->itens + lista->quantidade++;
    novo->id = lista->proximo_id++;
    novo->vida = vida;
    novo->passo = 0;
    novo->rota = rota;
    return 1;
}

Inimigo *inimigos_buscar(const ListaInimigos *lista, int id)
{
    for (int i = 0; i < lista->quantidade; i++) {
        Inimigo *p = lista->itens + i;
        if (p->id == id)
            return p;
    }
    return NULL;
}

int inimigos_remover(ListaInimigos *lista, int id)
{
    Inimigo *p = inimigos_buscar(lista, id);
    if (p == NULL)
        return 0;
    /* puxa os seguintes, mantendo a ordem de entrada */
    for (Inimigo *fim = lista->itens + lista->quantidade - 1; p < fim; p++)
        *p = *(p + 1);
    lista->quantidade--;
    return 1;
}

void inimigos_avancar(ListaInimigos *lista, const Rota *rotas)
{
    for (int i = 0; i < lista->quantidade; i++) {
        Inimigo *p = lista->itens + i;
        if (p->passo < rotas[p->rota].tamanho - 1)
            p->passo++;
    }
}

void inimigos_liberar(ListaInimigos *lista)
{
    free(lista->itens);
    inimigos_iniciar(lista);
}
