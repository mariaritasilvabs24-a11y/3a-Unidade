# Introdução e Metodologia

Este relatório apresenta os resultados obtidos com os programas em C desenvolvidos para a atividade sobre localização de municípios e grafos.

Cada município foi representado por um vértice. Para calcular a distância entre dois municípios, utilizou-se a fórmula de Haversine, adotando o raio médio da Terra $R = 6371\text{ km}$:

$$
\begin{aligned}
a &= \sin^2\left(\frac{\Delta\varphi}{2}\right)
+ \cos(\varphi_1)\cos(\varphi_2)
\sin^2\left(\frac{\Delta\lambda}{2}\right) \\
c &= 2\,\mathrm{atan2}\left(\sqrt{a},\sqrt{1-a}\right) \\
d &= R \cdot c
\end{aligned}
$$

As coordenadas foram obtidas pela biblioteca IBGE a partir da caixa envolvente aproximada de cada município. Portanto, as distâncias calculadas representam a distância geográfica em linha reta e não o percurso por rodovias.

## Questão 1 — Distância entre duas cidades

Os dados utilizados estão apresentados na Tabela.

| Município | Código IBGE | Latitude | Longitude |
|:---|---:|---:|---:|
| Pau dos Ferros | 2409407 | $-6{,}102950$ | $-38{,}158300$ |
| Mossoró | 2408003 | $-5{,}185750$ | $-37{,}347100$ |

Aplicando a fórmula de Haversine às coordenadas dos municípios, a distância resultante foi de **135,86 km**.


## Questão 2 — Dez municípios mais próximos de Pau dos Ferros

Foram consultados os municípios do Rio Grande do Norte, da Paraíba e do Ceará. As distâncias em relação a Pau dos Ferros foram armazenadas e ordenadas em ordem crescente. Os dez municípios mais próximos, excluindo Pau dos Ferros, estão apresentados na Tabela.

| Pos. | Município | UF | Código | Distância |
|---:|---|---|---:|---:|
| 1 | Francisco Dantas | RN | 2403905 | 9,38 km |
| 2 | São Francisco do Oeste | RN | 2411908 | 12,58 km |
| 3 | Rafael Fernandes | RN | 2410504 | 13,21 km |
| 4 | Encanto | RN | 2403301 | 16,80 km |
| 5 | Portalegre | RN | 2410207 | 17,13 km |
| 6 | Serrinha dos Pintos | RN | 2413557 | 18,87 km |
| 7 | Ereré | CE | 2304277 | 19,31 km |
| 8 | Marcelino Vieira | RN | 2407302 | 19,84 km |
| 9 | Água Nova | RN | 2400406 | 20,94 km |
| 10 | Taboleiro Grande | RN | 2413805 | 22,96 km |


## Questão 3 — Cidades em um raio geográfico

Calculou-se a distância de cada município do Rio Grande do Norte até Mossoró e até Pau dos Ferros. Foram selecionados apenas aqueles que estavam simultaneamente a até 100 km das duas cidades. Foram encontrados 8 municípios, apresentados na Tabela.

| Município | Distância até Mossoró | Distância até Pau dos Ferros |
|---|---:|---:|
| Apodi | 75,67 km | 61,85 km |
| Campo Grande | 79,22 km | 96,03 km |
| Caraúbas | 70,67 km | 72,90 km |
| Felipe Guerra | 52,18 km | 83,70 km |
| Itaú | 94,38 km | 41,73 km |
| Janduís | 91,14 km | 76,38 km |
| Olho d'Água do Borges | 97,06 km | 51,31 km |
| Severiano Melo | 95,15 km | 41,94 km |


**Quantidade encontrada:** 8 municípios.

## Questão 4

Não há questão 4 registrada no documento recebido, por isso não foi incluído nenhum resultado no relatório.

## Questão 5 — Existe rota entre duas cidades?

Grafo construído:

- Municípios do Rio Grande do Norte: 166
- Arestas com distância máxima de 20 km: 310

**Resultado:** não existe rota entre Pau dos Ferros e Natal com o limite de 20 km. Portanto, essas conexões não são suficientes para ligar as duas cidades.

## Questão 6 — Menor rota por distância

 Menor rota entre Pau dos Ferros e João Pessoa via Dijkstra, com limite de 30 km por trecho.

- Estados considerados: Rio Grande do Norte, Ceará e Paraíba
- Municípios analisados: 574
- Arestas consideradas com distância máxima de 30 km: 2368

| Trecho | Origem | Destino | Distância (km) |
|---:|---|---|---:|
| 1 | Pau dos Ferros (RN) | Antônio Martins (RN) | 29,05 km |
| 2 | Antônio Martins (RN) | Catolé do Rocha (PB) | 26,66 km |
| 3 | Catolé do Rocha (PB) | São Bento (PB) | 28,82 km |
| 4 | São Bento (PB) | Serra Negra do Norte (RN) | 19,25 km |
| 5 | Serra Negra do Norte (RN) | São João do Sabugi (RN) | 23,29 km |
| 6 | São João do Sabugi (RN) | Várzea (PB) | 17,51 km |
| 7 | Várzea (PB) | São José do Sabugi (PB) | 26,13 km |
| 8 | São José do Sabugi (PB) | Equador (RN) | 18,73 km |
| 9 | Equador (RN) | São Vicente do Seridó (PB) | 23,95 km |
| 10 | São Vicente do Seridó (PB) | Olivedos (PB) | 22,60 km |
| 11 | Olivedos (PB) | Pocinhos (PB) | 19,96 km |
| 12 | Pocinhos (PB) | Montadas (PB) | 17,46 km |
| 13 | Montadas (PB) | Matinhas (PB) | 19,11 km |
| 14 | Matinhas (PB) | Juarez Távora (PB) | 22,08 km |
| 15 | Juarez Távora (PB) | Gurinhém (PB) | 14,16 km |
| 16 | Gurinhém (PB) | Riachão do Poço (PB) | 16,47 km |
| 17 | Riachão do Poço (PB) | Cruz do Espírito Santo (PB) | 20,12 km |
| 18 | Cruz do Espírito Santo (PB) | João Pessoa (PB) | 25,69 km |


**Distância total:** 391,06 km.

