#include <math.h>
#include <stdio.h>
#include <stdbool.h>
#include <float.h>
#include "ibge_api.h"

#define RAIO_TERRA_KM 6371.0

#define PI 3.14159265358979323846

#define CODIGO_PAU_DOS_FERROS 2409407

#define CODIGO_JOAO_PESSOA 2507507

#define DISTANCIA_MAXIMA_KM 30.0 // Limite máximo por trecho (aresta) permitido na rota

#define MAX_CIDADES 700 // Capacidade para armazenar os 574 municípios de RN, CE e PB

typedef struct {
    int codigos[MAX_CIDADES];
    int total;
} ListaCodigos;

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

// Retorna a sigla da UF a partir dos dois primeiros dígitos do código IBGE
const char* obterUF(int codigo) {
    int uf = codigo / 100000;
    if (uf == 23) return "CE";
    if (uf == 24) return "RN";
    if (uf == 25) return "PB";
    return "??";
}

// Callback que filtra apenas os municípios do CE (23), RN (24) e PB (25)
int coletarCodigosNordeste(int codigo, const char *nome, void *contexto) {
    (void)nome;
    int uf = codigo / 100000;
    if (uf == 23 || uf == 24 || uf == 25) {
        ListaCodigos *lista = (ListaCodigos *)contexto;
        if (lista->total < MAX_CIDADES) {
            lista->codigos[lista->total++] = codigo;
        }
    }
    return 1;
}

// encontra o caminho de menor distância acumulada respeitando o limite por aresta
bool dijkstra(int n, double distMat[MAX_CIDADES][MAX_CIDADES], double limite,
              int origem, int destino, double dist[], int anterior[]) {
    bool visitado[MAX_CIDADES];

    for (int i = 0; i < n; i++) {
        dist[i] = DBL_MAX; // Inicializa todas as distâncias como infinito
        anterior[i] = -1; // Armazena o predecessor para reconstruir o caminho
        visitado[i] = false;
    }

    dist[origem] = 0.0;

    for (int passo = 0; passo < n; passo++) {
        int u = -1;
        double menor = DBL_MAX;

        for (int i = 0; i < n; i++) {
            if (!visitado[i] && dist[i] < menor) {
                menor = dist[i];
                u = i;
            }
        }

        if (u == -1 || u == destino) break;
        visitado[u] = true;

        for (int v = 0; v < n; v++) {
            double peso = distMat[u][v];
            if (!visitado[v] && peso <= limite && dist[u] + peso < dist[v]) {
                dist[v] = dist[u] + peso;
                anterior[v] = u;
            }
        }
    }

    return dist[destino] < DBL_MAX;
}

int main() {
    ListaCodigos lista = { .total = 0 };
    ibgeListarMunicipios(coletarCodigosNordeste, &lista);

    static Municipio cidades[MAX_CIDADES];
    int n = 0;
    int idxOrigem = -1, idxDestino = -1;

    // Carrega os vértices do grafo (RN, CE e PB) e identifica origem e destino
    printf("Carregando dados dos municipios do RN, CE e PB...\n");
    for (int i = 0; i < lista.total; i++) {
        if (ibgeBuscarMunicipio(lista.codigos[i], &cidades[n]) == IBGE_OK) {
            if (cidades[n].codigo == CODIGO_PAU_DOS_FERROS) idxOrigem = n;
            if (cidades[n].codigo == CODIGO_JOAO_PESSOA) idxDestino = n;
            n++;
        }
    }

    if (idxOrigem == -1 || idxDestino == -1) {
        printf("Erro ao localizar Pau dos Ferros ou Joao Pessoa.\n");
        return 1;
    }

    // Matriz com todas as distancias par a par
    static double distMat[MAX_CIDADES][MAX_CIDADES];
    int totalArestas = 0;

    for (int i = 0; i < n; i++) {
        distMat[i][i] = 0.0;
        for (int j = i + 1; j < n; j++) {
            double d = calcularDistanciaHaversine(
                cidades[i].latitude, cidades[i].longitude,
                cidades[j].latitude, cidades[j].longitude
            );
            distMat[i][j] = d;
            distMat[j][i] = d;
            if (d <= DISTANCIA_MAXIMA_KM) {
                totalArestas++;
            }
        }
    }

    printf("\n=== Questao 6: Menor Rota (Dijkstra) - Pau dos Ferros a Joao Pessoa ===\n");
    printf("Vertices (RN + CE + PB): %d | Arestas (<= %.0f km): %d\n\n", n, DISTANCIA_MAXIMA_KM, totalArestas);

    double dist[MAX_CIDADES];
    int anterior[MAX_CIDADES];

    if (dijkstra(n, distMat, DISTANCIA_MAXIMA_KM, idxOrigem, idxDestino, dist, anterior)) {
        // Reconstrói o caminho mínimo de trás para frente usando o vetor anterior[]
        int caminho[MAX_CIDADES];
        int tam = 0;
        for (int v = idxDestino; v != -1; v = anterior[v]) {
            caminho[tam++] = v;
        }

        printf("Rota encontrada (%d trechos):\n\n", tam - 1);
        int passo = 1;
        for (int i = tam - 1; i > 0; i--) {
            int u = caminho[i];
            int v = caminho[i - 1];
            printf("%2d. %s (%s) -> %s (%s) : %.2f km\n",
                   passo++,
                   cidades[u].nome, obterUF(cidades[u].codigo),
                   cidades[v].nome, obterUF(cidades[v].codigo),
                   distMat[u][v]);
        }
        printf("\nDistancia total acumulada: %.2f km\n", dist[idxDestino]);
    } else {
        printf("Resultado: NAO existe rota possivel com limite de %.0f km.\n", DISTANCIA_MAXIMA_KM);

        // Descobre o menor limite inteiro (ou em passos de 0.5 km) que torna a rota possivel
        double limiteTeste = DISTANCIA_MAXIMA_KM + 0.5;
        while (limiteTeste <= 200.0) {
            if (dijkstra(n, distMat, limiteTeste, idxOrigem, idxDestino, dist, anterior)) {
                printf("Limite minimo sugerido para viabilizar a rota: %.1f km (distancia total: %.2f km)\n",
                       limiteTeste, dist[idxDestino]);
                break;
            }
            limiteTeste += 0.5;
        }
    }

    return 0;
}
