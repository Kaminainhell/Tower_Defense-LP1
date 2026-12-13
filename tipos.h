#ifndef TIPOS_H
#define TIPOS_H

/* Estruturas compartilhadas por toda a equipe */
typedef struct { int linha, coluna; } Posicao;

typedef struct {
    int linhas, colunas;
    char **celulas;          /* matriz alocada dinamicamente */
} Mapa;

typedef struct {
    Posicao pos;
    char simbolo;
    int dano, alcance, custo;
} Torre;

typedef struct {
    int id;
    int vida;
    int passo;               /* indice no caminho */
} Inimigo;

typedef struct {
    int vida_castelo, moedas, pontos, fase;
} Jogo;

#endif
