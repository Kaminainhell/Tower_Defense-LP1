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

#define MAX_ROTAS 4

typedef struct {
    Posicao *casas;          /* posicoes de S ate C */
    int tamanho;
} Rota;

typedef struct {
    int id;
    int rota;                /* qual caminho o inimigo segue */
    int vida;
    int passo;               /* indice no caminho */
} Inimigo;

typedef struct {
    int vida_castelo, moedas, pontos, fase;
} Jogo;

#endif
