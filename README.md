# Tower Defense no terminal

Jogo por turnos, sem fim: defenda o castelo e faça o máximo de pontos.

## Compilar e rodar
Linux/WSL:

    make
    ./jogo

Windows (MinGW):

    gcc -Wall -Wextra -g main.c mapa.c inimigo.c jogo.c torre.c ranking.c -o jogo.exe
    .\jogo.exe

Execute na pasta onde estão `mapa.txt` e `ranking.txt`.

## Como jogar
- Compre torres digitando `tipo linha coluna` (ex.: `A 0 2`), somente em terreno `.`
- Enter sem digitar nada passa o turno.
- O jogo começa com 300 moedas e o castelo com 100 de vida.
- Cada inimigo morto dá 1 ponto e 100 moedas.
- Quem chega ao castelo causa dano igual à vida restante.
- A fase n tem 2+n inimigos com 10+5(n-1) de vida.

| Torre | Letra | Dano | Alcance | Custo |
|---|---|---|---|---|
| Arqueiro | A | 3 | 2 | 100 |
| Canhão | K | 8 | 1 | 200 |
| Mago | M | 5 | 3 | 300 |

## Arquivos de dados
- `mapa.txt`: primeira linha com `linhas colunas`; depois o desenho (`S` entrada, `#` caminho,
  `.` livre, `C` castelo). Cada `S` inicia uma rota
  (até 4) que termina no castelo, sem bifurcações nem trechos encostados. Os inimigos se revezam
  entre as rotas. `mapa_pequeno.txt` traz um mapa menor, de rota única.
- `ranking.txt`: uma pontuação por linha, no formato `pontos;nome`.

## Módulos
| Módulo | Responsabilidade |
|---|---|
| `tipos.h` | structs compartilhadas |
| `mapa` | leitura, exibição e caminho |
| `inimigo` | inserção, busca, remoção e movimento |
| `torre` | tipos, compra e posicionamento |
| `jogo` | combate, dano e fases |
| `ranking` | carregamento, ordenação e gravação |
| `main.c` | interação com o jogador e loop do jogo |

## Conteúdos obrigatórios
- **Ponteiros:** percurso do caminho, dos inimigos, das torres e do ranking.
- **Vetores:** inimigos com inserção, busca e remoção.
- **Matrizes:** mapa `char **` lido, processado e exibido.
- **Alocação dinâmica:** `malloc`, `calloc`, `realloc` e `free`.
- **Arquivos:** mapa (leitura) e ranking (leitura e gravação).
- **Structs:** `Mapa`, `Torre`, `Inimigo`, `Jogo`, `Registro` e coleções.
