#include <stdio.h>
#include "mapa.h"

int main(void)
{
    Mapa mapa;

    if (!mapa_carregar(&mapa, "mapa.txt")) {
        fprintf(stderr, "Erro ao carregar mapa.txt\n");
        return 1;
    }
    mapa_exibir(&mapa);
    mapa_liberar(&mapa);
    return 0;
}
