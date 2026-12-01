# Trabalho 3a Unidade LAED2

## Autores
* Maria Rita de Almeida Silva - 2023011844 
* Fernando Gomes Teixeira - 2026022624
* Francisco Orlando Queiroz da Silva - 2022010340



Trabalho em C que consulta municípios pela biblioteca IBGE e implementa exercícios de distância geográfica e grafos.

As distâncias são calculadas pela fórmula de Haversine, usando raio terrestre de 6371 km e as coordenadas aproximadas fornecidas pela biblioteca. Elas representam distâncias em linha reta, não distâncias rodoviárias.

## Estrutura do projeto

- `src/`: programas das questões e listagem de municípios.
- `include/ibge_api.h`: interface da biblioteca IBGE.
- `lib/libibge.so`: biblioteca compartilhada usada pelos programas.
- `sample/consulta_cidade.c`: exemplo de uso da biblioteca.
- `docs/`: instruções e materiais da atividade fornecidos pelo professor, incluindo o enunciado, o uso da biblioteca e o fluxograma.
- `RESULTADOS.md`: relatório com resultados, tabelas e visualização da rota da Questão 8.
- `Makefile`: comandos de compilação e limpeza.


## Questões implementadas

| Programa | Exercício |
|---|---|
| `questao1` | Distância entre Pau dos Ferros e Mossoró |
| `questao2` | Dez municípios mais próximos de Pau dos Ferros |
| `questao3` | Municípios até 100 km de Mossoró e Pau dos Ferros |
| `questao5` | Busca de rota entre Pau dos Ferros e Natal usando BFS |
| `questao6` | Menor rota entre Pau dos Ferros e João Pessoa usando Dijkstra |
| `questao7` | Município com mais vizinhos por unidade federativa |
| `questao8` | Caixeiro viajante com vizinho mais próximo e otimização 2-opt |

O enunciado fornecido não contém uma Questão 4. A rota da Questão 8 é uma aproximação heurística; o algoritmo utilizado não garante o ótimo global.

## Compilar e executar

O projeto foi configurado para GCC em Linux ou WSL. É necessário ter GCC, `curl` e acesso à internet para as consultas à API do IBGE. A biblioteca `libibge.so` já está incluída.

Na raiz do projeto, compile todos os programas:

```bash
make
```

Para compilar apenas uma questão e executá-la, por exemplo:

```bash
make questao7
./questao7
```

Os outros alvos podem ser usados do mesmo modo, como `questao1`, `questao2`, `questao3`, `questao5`, `questao6` e `questao8`. Para remover os executáveis gerados pelo Makefile:

```bash
make clean
```

## Relatório e materiais

Consulte [RESULTADOS.md](RESULTADOS.md) para os dados obtidos.
Para os requisitos completos, algoritmos esperados e coordenadas usadas, consulte [docs/atividade.md](docs/atividade.md). Instruções adicionais sobre a biblioteca estão em [docs/COMO_USAR.md](docs/COMO_USAR.md).
