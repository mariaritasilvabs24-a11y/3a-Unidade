CC = gcc
CFLAGS = -std=c11 -D_DEFAULT_SOURCE -Wall -Wextra -Wpedantic -Iinclude
LIBS = -Llib -libge -lm -Wl,-rpath,'$$ORIGIN/lib'

all: listarMunicipios questao1 questao2 questao3 questao5 questao6 questao7 questao8 questaox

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

questao7: src/questao7.c
	$(CC) $(CFLAGS) src/questao7.c $(LIBS) -o questao7

questao8: src/questao8.c
	$(CC) $(CFLAGS) src/questao8.c $(LIBS) -o questao8

questaox: src/questaox.c
	$(CC) $(CFLAGS) src/questaox.c $(LIBS) -o questaox

clean:
	rm -f listarMunicipios questao1 questao2 questao3 questao5 questao6 questao7 questao8 questaox