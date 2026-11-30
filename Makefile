CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
LIBS = -Llib -libge -lm -Wl,-rpath,'$$ORIGIN/lib'

all: listarMunicipios questao1 questao2 questao3 questao5 questao6

listarMunicipios: src/listarMunicipios.c
	$(CC) $(CFLAGS) src/listarMunicipios.c $(LIBS) -o listarMunicipios

questao1: src/questao1.c
	$(CC) $(CFLAGS) src/questao1.c $(LIBS) -o questao1

questao2: src/questao2.c
	$(CC) $(CFLAGS) src/questao2.c $(LIBS) -o questao2

questao3: src/questao3.c
	$(CC) $(CFLAGS) src/questao3.c $(LIBS) -o questao3

questao5: src/questao5.c
	$(CC) $(CFLAGS) src/questao5.c $(LIBS) -o questao5

questao6: src/questao6.c
	$(CC) $(CFLAGS) src/questao6.c $(LIBS) -o questao6


clean:
	rm -f listarMunicipios questao1 questao2 questao3 questao5 questao6