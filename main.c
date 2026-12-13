#include <stdio.h>
#include <stdlib.h>
#include "mapa.h"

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
    printf("\nCaminho com %d posicoes:\n", tamanho);
    for (const Posicao *p = caminho; p < caminho + tamanho; p++)
        printf("(%d,%d) ", p->linha, p->coluna);
    printf("\n");

    free(caminho);
    mapa_liberar(&mapa);
    return 0;
}
