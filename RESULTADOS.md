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

## Questão 7 — Município com mais vizinhos por estado

Na execução registrada, foram analisados 5.570 municípios; uma consulta falhou por problema de rede. O grafo não direcionado teve 2.965 arestas entre municípios separados por até 15 km. A tabela mostra todos os municípios empatados com o maior número de vizinhos em cada UF. Para as UFs cujo grau máximo foi zero, os municípios empatados foram agrupados para evitar repetir linhas idênticas.

| UF | Município(s) com maior número de vizinhos | Código IBGE | Vizinhos | Vizinhos em outra UF |
|:---:|---|---:|---:|---:|
| AC | Todos os 22 municípios empatados | — | 0 | 0 |
| AL | São Brás | 2708204 | 4 | 2 |
| AL | Jacaré dos Homens | 2703403 | 4 | 0 |
| AL | Taquarana | 2709103 | 4 | 0 |
| AL | Monteirópolis | 2705408 | 4 | 0 |
| AL | Tanque d'Arca | 2709004 | 4 | 0 |
| AL | Belém | 2700805 | 4 | 0 |
| AL | Olho d'Água das Flores | 2705705 | 4 | 0 |
| AL | Mar Vermelho | 2704906 | 4 | 0 |
| AL | Porto de Pedras | 2707404 | 4 | 0 |
| AL | Jundiá | 2703908 | 4 | 0 |
| AL | Novo Lino | 2705606 | 4 | 1 |
| AL | Colônia Leopoldina | 2702108 | 4 | 2 |
| AL | Campestre | 2701357 | 4 | 1 |
| AM | Nhamundá | 1303007 | 1 | 1 |
| AP | Itaubal | 1600253 | 1 | 0 |
| AP | Macapá | 1600303 | 1 | 0 |
| BA | Muniz Ferreira | 2922201 | 5 | 0 |
| BA | Cruz das Almas | 2909802 | 5 | 0 |
| BA | Governador Mangabeira | 2911600 | 5 | 0 |
| CE | Acarape | 2300150 | 3 | 0 |
| CE | Itaitinga | 2306256 | 3 | 0 |
| CE | Maracanaú | 2307650 | 3 | 0 |
| CE | Uruburetama | 2313807 | 3 | 0 |
| DF | Brasília | 5300108 | 0 | 0 |
| ES | Bom Jesus do Norte | 3201100 | 3 | 1 |
| ES | Apiacá | 3200508 | 3 | 1 |
| ES | São José do Calçado | 3204807 | 3 | 1 |
| GO | Nova Veneza | 5215009 | 4 | 0 |
| MA | Esperantinópolis | 2104008 | 2 | 0 |
| MA | Bernardo do Mearim | 2101939 | 2 | 0 |
| MA | Pedreiras | 2108207 | 2 | 0 |
| MA | Lago dos Rodrigues | 2105948 | 2 | 0 |
| MA | Igarapé Grande | 2105203 | 2 | 0 |
| MA | Trizidela do Vale | 2112233 | 2 | 0 |
| MA | Lago do Junco | 2105807 | 2 | 0 |
| MA | Matinha | 2106508 | 2 | 0 |
| MA | Olinda Nova do Maranhão | 2107456 | 2 | 0 |
| MA | São Vicente Ferrer | 2111706 | 2 | 0 |
| MA | São Bento | 2110500 | 2 | 0 |
| MA | Paço do Lumiar | 2107506 | 2 | 0 |
| MA | Luís Domingues | 2106201 | 2 | 0 |
| MG | Guarará | 3128501 | 6 | 0 |
| MG | São José da Lapa | 3162955 | 6 | 0 |
| MS | Todos os 79 municípios empatados | — | 0 | 0 |
| MT | Todos os 141 municípios empatados | — | 0 | 0 |
| PA | Ananindeua | 1500800 | 3 | 0 |
| PB | Lagoa Seca | 2508307 | 8 | 0 |
| PB | Pirpirituba | 2511806 | 8 | 0 |
| PB | Lagoa de Dentro | 2508208 | 8 | 0 |
| PE | Igarassu | 2606804 | 6 | 0 |
| PI | Lagoinha do Piauí | 2205540 | 5 | 0 |
| PR | Doutor Camargo | 4107306 | 4 | 0 |
| PR | Indianópolis | 4110409 | 4 | 0 |
| PR | Ourizona | 4117404 | 4 | 0 |
| PR | Japurá | 4112405 | 4 | 0 |
| PR | São Manoel do Paraná | 4125555 | 4 | 0 |
| PR | Flórida | 4108106 | 4 | 0 |
| RJ | Mesquita | 3302858 | 5 | 0 |
| RN | Luís Gomes | 2407005 | 8 | 3 |
| RO | Todos os 52 municípios empatados | — | 0 | 0 |
| RR | Todos os 15 municípios empatados | — | 0 | 0 |
| RS | Lindolfo Collor | 4311627 | 9 | 0 |
| RS | Presidente Lucena | 4315149 | 9 | 0 |
| RS | Bom Princípio | 4302352 | 9 | 0 |
| RS | Tupandi | 4322251 | 9 | 0 |
| SC | Sul Brasil | 4217758 | 8 | 0 |
| SC | Bom Jesus do Oeste | 4202578 | 8 | 0 |
| SE | Divina Pastora | 2802007 | 7 | 0 |
| SP | Suzano | 3552502 | 7 | 0 |
| SP | Itapevi | 3522505 | 7 | 0 |
| SP | Carapicuíba | 3510609 | 7 | 0 |
| SP | Jandira | 3525003 | 7 | 0 |
| TO | Novo Alegre | 1715150 | 2 | 1 |
| TO | Combinado | 1705557 | 2 | 1 |

## Questão 8 — Caixeiro viajante

Foi construído um grafo completo com os 19 municípios do Rio Grande do Norte iniciados pelas letras A ou B. O grafo possui 171 arestas, uma para cada par de municípios, com pesos calculados pela fórmula de Haversine.

A rota inicial foi gerada pelo método do vizinho mais próximo, partindo de Acari. Em seguida, o algoritmo 2-opt tentou reduzir a distância invertendo segmentos da rota.

- Distância da rota inicial: **1.142,58 km**
- Distância após a otimização 2-opt: **1.021,13 km**

| Trecho | Origem | Destino | Distância (km) |
|---:|---|---|---:|
| 1 | Acari | Alexandria | 148,77 |
| 2 | Alexandria | Água Nova | 40,48 |
| 3 | Água Nova | Antônio Martins | 43,66 |
| 4 | Antônio Martins | Almino Afonso | 19,93 |
| 5 | Almino Afonso | Apodi | 60,13 |
| 6 | Apodi | Baraúna | 66,29 |
| 7 | Baraúna | Areia Branca | 69,37 |
| 8 | Areia Branca | Assú | 63,45 |
| 9 | Assú | Alto do Rodrigues | 44,81 |
| 10 | Alto do Rodrigues | Afonso Bezerra | 16,26 |
| 11 | Afonso Bezerra | Angicos | 22,97 |
| 12 | Angicos | Bento Fernandes | 80,82 |
| 13 | Bento Fernandes | Arez | 86,89 |
| 14 | Arez | Baía Formosa | 30,33 |
| 15 | Baía Formosa | Brejinho | 43,86 |
| 16 | Brejinho | Bom Jesus | 32,61 |
| 17 | Bom Jesus | Barcelona | 37,61 |
| 18 | Barcelona | Bodó | 56,22 |
| 19 | Bodó | Acari | 56,67 |

**Distância geográfica total após 2-opt:** 1.021,13 km.

O método do vizinho mais próximo com 2-opt é heurístico: melhora a rota inicial, mas não garante que encontrou a menor rota global. Portanto, 1.021,13 km é o resultado obtido pelo programa, não uma prova de ótimo.

### Visualização do percurso

[Abrir a rota completa no Google Maps](https://www.google.com/maps/dir/-6.423950,-36.639350/-6.365650,-37.984400/-6.208850,-38.314950/-6.213250,-37.920050/-6.156850,-37.748900/-5.628800,-37.865950/-5.081900,-37.627650/-5.021650,-37.004300/-5.592250,-37.005600/-5.342750,-36.687700/-5.484150,-36.650150/-5.642400,-36.516700/-5.670900,-35.786900/-6.195250,-35.204450/-6.419300,-35.047900/-6.215850,-35.387900/-6.005900,-35.593800/-5.985350,-35.933300/-5.954100,-36.440700/-6.423950,-36.639350/)

As distâncias da tabela são geográficas, calculadas em linha reta por Haversine. No Google Maps, a distância rodoviária exibida para o percurso completo foi de **1.502 km**, cerca de **481 km (47,1%)** a mais que o total geográfico de 1.021,13 km. Essa diferença ocorre porque o Maps calcula o percurso pela malha rodoviária, enquanto Haversine mede linhas retas entre as coordenadas.
