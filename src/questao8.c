#include <math.h>
#include <stdio.h>
#include <stdbool.h>
#include "ibge_api.h"

#define RAIO_TERRA_KM 6371.0

#define PI 3.14159265358979323846

#define N 19 // 19 municípios do RN iniciados com as letras A ou B

// Representa cada vértice do Problema do Caixeiro Viajante (TSP)
typedef struct {
    int codigo;
    const char *nome;
    double lat;
    double lon;
} CidadeTSP;

// Lista inicial com os 19 municípios-alvo e coordenadas de fallback
static CidadeTSP cidades[N] = {
    {2400109, "Acari",             -6.423950, -36.639350},
    {2400208, "Assu",              -5.592250, -37.005600},
    {2400307, "Afonso Bezerra",    -5.484150, -36.650150},
    {2400406, "Agua Nova",         -6.208850, -38.314950},
    {2400505, "Alexandria",        -6.365650, -37.984400},
    {2400604, "Almino Afonso",     -6.156850, -37.748900},
    {2400703, "Alto do Rodrigues", -5.342750, -36.687700},
    {2400802, "Angicos",           -5.642400, -36.516700},
    {2400901, "Antonio Martins",   -6.213250, -37.920050},
    {2401008, "Apodi",             -5.628800, -37.865950},
    {2401107, "Areia Branca",      -5.021650, -37.004300},
    {2401206, "Ares",              -6.195250, -35.204450},
    {2401404, "Baia Formosa",      -6.419300, -35.047900},
    {2401453, "Barauna",           -5.081900, -37.627650},
    {2401503, "Barcelona",         -5.985350, -35.933300},
    {2401602, "Bento Fernandes",   -5.670900, -35.786900},
    {2401651, "Bodo",              -5.954100, -36.440700},
    {2401701, "Bom Jesus",         -6.005900, -35.593800},
    {2401800, "Brejinho",          -6.215850, -35.387900}
};


static double distMat[N][N]; // Matriz de adjacência do grafo completo K_19 (171 arestas ponderadas)

double grausParaRadianos(double graus) {
    return graus * (PI / 180.0);
}

// Fórmula de Haversine
double calcularDistanciaHaversine(double lat1, double lon1, double lat2, double lon2) {
    double dLat = grausParaRadianos(lat2 - lat1);
    double dLon = grausParaRadianos(lon2 - lon1);
    double radLat1 = grausParaRadianos(lat1);
    double radLat2 = grausParaRadianos(lat2);

    double a = sin(dLat / 2.0) * sin(dLat / 2.0) +
               cos(radLat1) * cos(radLat2) *
               sin(dLon / 2.0) * sin(dLon / 2.0);
    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));
    return RAIO_TERRA_KM * c;
}

// Soma as distâncias dos N trechos que formam o ciclo hamiltoniano fechado
double custoTotalRota(const int rota[N + 1]) {
    double soma = 0.0;
    for (int i = 0; i < N; i++) {
        soma += distMat[rota[i]][rota[i + 1]];
    }
    return soma;
}

// Inverte a ordem das cidades entre os índices i e k
void inverterSegmento(int rota[N + 1], int i, int k) {
    while (i < k) {
        int tmp = rota[i];
        rota[i] = rota[k];
        rota[k] = tmp;
        i++;
        k--;
    }
}

int main() {
    // Atualiza as coordenadas de cada município em tempo real pela API do IBGE
    for (int i = 0; i < N; i++) {
        Municipio m;
        if (ibgeBuscarMunicipio(cidades[i].codigo, &m) == IBGE_OK) {
            cidades[i].lat = m.latitude;
            cidades[i].lon = m.longitude;
        }
    }

    for (int i = 0; i < N; i++) {
        distMat[i][i] = 0.0;
        for (int j = i + 1; j < N; j++) {
            double d = calcularDistanciaHaversine(
                cidades[i].lat, cidades[i].lon,
                cidades[j].lat, cidades[j].lon
            );
            distMat[i][j] = d;
            distMat[j][i] = d;
        }
    }

    // Etapa 1: Vizinho Mais Próximo partindo de Acari (índice 0)
    int rota[N + 1];
    bool visitado[N] = { false };
    rota[0] = 0;
    visitado[0] = true;

    for (int passo = 1; passo < N; passo++) {
        int atual = rota[passo - 1];
        int prox = -1;
        double menor = 1e18;

        for (int j = 0; j < N; j++) {
            if (!visitado[j] && distMat[atual][j] < menor) {
                menor = distMat[atual][j];
                prox = j;
            }
        }
        rota[passo] = prox;
        visitado[prox] = true;
    }
    rota[N] = 0; // Fecha o ciclo retornando à cidade inicial 

    double custoInicial = custoTotalRota(rota);

    // Etapa 2: Otimização 2-opt para descruzar arestas e reduzir a distância total
    bool melhorou = true;
    while (melhorou) {
        melhorou = false;
        for (int i = 1; i < N - 1; i++) {
            for (int k = i + 1; k < N; k++) {
                double antes = distMat[rota[i - 1]][rota[i]] + distMat[rota[k]][rota[k + 1]];
                double depois = distMat[rota[i - 1]][rota[k]] + distMat[rota[i]][rota[k + 1]];
                if (depois + 1e-9 < antes) {
                    inverterSegmento(rota, i, k);
                    melhorou = true;
                }
            }
        }
    }

    double custoOtimo = custoTotalRota(rota);

    printf("=== Questao 8: Caixeiro Viajante (19 Municipios RN - Letras A e B) ===\n");
    printf("Grafo completo: %d vertices | %d arestas\n", N, N * (N - 1) / 2);
    printf("Distancia Vizinho Mais Proximo: %.2f km\n", custoInicial);
    printf("Distancia apos otimizacao 2-opt: %.2f km\n\n", custoOtimo);

    printf("%-6s | %-20s -> %-20s | %-12s\n", "Trecho", "Origem", "Destino", "Distancia");
    printf("-------+----------------------+----------------------+-------------\n");
    for (int i = 0; i < N; i++) {
        int u = rota[i];
        int v = rota[i + 1];
        printf("%02d     | %-20s -> %-20s | %7.2f km\n",
               i + 1, cidades[u].nome, cidades[v].nome, distMat[u][v]);
    }
    printf("-------+----------------------+----------------------+-------------\n");
    printf("DISTANCIA GEOGRAFICA TOTAL (HAVERSINE): %.2f km\n\n", custoOtimo);

    // Gera URLs diretas do Google Maps para inspeção visual do percurso
    printf("Trecho 1 Google Maps (Acari ate 10a cidade):\nhttps://www.google.com/maps/dir/");
    for (int i = 0; i <= 10; i++) {
        printf("%.6f,%.6f/", cidades[rota[i]].lat, cidades[rota[i]].lon);
    }
    printf("\n\nTrecho 2 Google Maps (10a cidade ate retorno em Acari):\nhttps://www.google.com/maps/dir/");
    for (int i = 10; i <= N; i++) {
        printf("%.6f,%.6f/", cidades[rota[i]].lat, cidades[rota[i]].lon);
    }
    printf("\n\nTeste de rota completa em um unico link do Google Maps:\nhttps://www.google.com/maps/dir/");
    for (int i = 0; i <= N; i++) {
        printf("%.6f,%.6f/", cidades[rota[i]].lat, cidades[rota[i]].lon);
    }
    printf("\n");

    return 0;
}
