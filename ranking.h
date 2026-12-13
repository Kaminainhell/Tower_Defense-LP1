#ifndef RANKING_H
#define RANKING_H

#define TAM_NOME 32

typedef struct {
    char nome[TAM_NOME];
    int pontos;
} Registro;

typedef struct {
    Registro *itens;         /* vetor dinamico */
    int quantidade;
} Ranking;

/* Arquivo inexistente conta como ranking vazio. Retorna 0 em caso de erro */
int ranking_carregar(Ranking *r, const char *arquivo);
int ranking_inserir(Ranking *r, const char *nome, int pontos);
int ranking_salvar(const Ranking *r, const char *arquivo);
void ranking_exibir(const Ranking *r, int maximo);
void ranking_liberar(Ranking *r);

#endif
