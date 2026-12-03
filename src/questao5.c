#include <math.h>
#include <stdio.h>
#include <stdbool.h>
#include "ibge_api.h"

#define RAIO_TERRA_KM 6371.0

#define PI 3.14159265358979323846

#define CODIGO_PAU_DOS_FERROS 2409407

#define CODIGO_NATAL 2408102

#define DISTANCIA_MAXIMA_KM 20.0 // Limite máximo de distância para criar uma aresta entre duas cidades

#define MAX_CIDADES_RN 200 // Capacidade para armazenar os 167 municípios do RN

typedef struct {
    int codigos[MAX_CIDADES_RN];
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

// Callback que filtra apenas os municípios do Rio Grande do Norte
int coletarCodigosRN(int codigo, const char *nome, void *contexto) {
    (void)nome;
    if (codigo / 100000 == 24) {
        ListaCodigos *lista = (ListaCodigos *)contexto;
        if (lista->total < MAX_CIDADES_RN) {
            lista->codigos[lista->total++] = codigo;
        }
    }
    return 1;
}

int main() {
    ListaCodigos lista = { .total = 0 };
    ibgeListarMunicipios(coletarCodigosRN, &lista);

    Municipio cidades[MAX_CIDADES_RN];
    int n = 0;
    int idxOrigem = -1, idxDestino = -1;

    // Carrega os vértices do grafo e identifica os índices de Pau dos Ferros e Natal
    for (int i = 0; i < lista.total; i++) {
        if (ibgeBuscarMunicipio(lista.codigos[i], &cidades[n]) == IBGE_OK) {
            if (cidades[n].codigo == CODIGO_PAU_DOS_FERROS) idxOrigem = n;
            if (cidades[n].codigo == CODIGO_NATAL) idxDestino = n;
            n++;
        }
    }

    if (idxOrigem == -1 || idxDestino == -1) {
        printf("Erro ao localizar Pau dos Ferros ou Natal.\n");
        return 1;
    }

    // Construção do grafo não direcionado via matriz de adjacência 
    double grafo[MAX_CIDADES_RN][MAX_CIDADES_RN];
    int totalArestas = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            grafo[i][j] = -1.0;
        }
    }

// Cria arestas simétricas entre pares de municípios separados por até 20 km
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double d = calcularDistanciaHaversine(
                cidades[i].latitude, cidades[i].longitude,
                cidades[j].latitude, cidades[j].longitude
            );
            if (d <= DISTANCIA_MAXIMA_KM) {
                grafo[i][j] = d;
                grafo[j][i] = d;
                totalArestas++;
            }
        }
    }

    printf("=== Questao 5: Rota entre Pau dos Ferros e Natal (limite %.0f km) ===\n", DISTANCIA_MAXIMA_KM);
    printf("Vertices (municipios do RN): %d | Arestas criadas: %d\n\n", n, totalArestas);

   // verifica alcançabilidade e encontra o caminho com menor número de saltos
    bool visitado[MAX_CIDADES_RN] = { false };
    int anterior[MAX_CIDADES_RN]; // Armazena o predecessor de cada vértice para reconstruir a rota
    int fila[MAX_CIDADES_RN];
    int inicio = 0, fim = 0;

    for (int i = 0; i < n; i++) anterior[i] = -1;

    visitado[idxOrigem] = true;
    fila[fim++] = idxOrigem;

    bool encontrou = false;

    while (inicio < fim) {
        int atual = fila[inicio++];
        if (atual == idxDestino) {
            encontrou = true;
            break;
        }

        for (int viz = 0; viz < n; viz++) {
            if (grafo[atual][viz] >= 0.0 && !visitado[viz]) {
                visitado[viz] = true;
                anterior[viz] = atual;
                fila[fim++] = viz;
            }
        }
    }

    // Reconstrói o caminho de trás para frente usando o vetor anterior[]
    if (encontrou) {
        int caminho[MAX_CIDADES_RN];
        int tamCaminho = 0;
        for (int v = idxDestino; v != -1; v = anterior[v]) {
            caminho[tamCaminho++] = v;
        }

        printf("Rota encontrada (%d saltos):\n", tamCaminho - 1);
        for (int i = tamCaminho - 1; i >= 0; i--) {
            printf("%s", cidades[caminho[i]].nome);
            if (i > 0) {
                int u = caminho[i];
                int v = caminho[i - 1];
                printf(" --(%.2f km)--> ", grafo[u][v]);
            }
        }
        printf("\n");
    } else {
        printf("Resultado: NAO existe rota possivel entre Pau dos Ferros e Natal.\n");
        printf("As conexoes de ate %.0f km nao sao suficientes para ligar as duas cidades.\n", DISTANCIA_MAXIMA_KM);
    }

    return 0;
}
