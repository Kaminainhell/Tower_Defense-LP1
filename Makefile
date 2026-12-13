jogo: *.c *.h
	gcc -Wall -Wextra -g main.c mapa.c inimigo.c jogo.c torre.c ranking.c -o jogo
