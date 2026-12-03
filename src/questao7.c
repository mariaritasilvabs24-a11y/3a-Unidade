#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "ibge_api.h"

#define RAIO_TERRA_KM 6371.0

#define PI 3.14159265358979323846

#define DISTANCIA_MAXIMA_KM 15.0 // Limite máximo de distância para considerar dois municípios vizinhos

#define MAX_MUNICIPIOS_BR 6000 // Capacidade para armazenar todos os 5.570 municípios do Brasil

// Representa um vértice do grafo nacional com grau total e conexões interestaduais
typedef struct {
    int codigo;
    char nome[100];
    double latitude;
    double longitude;
    int ufCodigo;
    int totalVizinhos;
    int vizinhosOutraUF;
} NoMunicipio;

// Armazena os códigos IBGE coletados na listagem inicial
typedef struct {
    int codigos[MAX_MUNICIPIOS_BR];
    int total;
} ListaCodigos;

// Mapeia o código numérico IBGE de 2 dígitos para a sigla da Unidade Federativa
typedef struct {
    int codigo;
    const char *sigla;
} InfoUF;

static const InfoUF UFS[27] = {
    {12, "AC"}, {27, "AL"}, {13, "AM"}, {16, "AP"}, {29, "BA"},
    {23, "CE"}, {53, "DF"}, {32, "ES"}, {52, "GO"}, {21, "MA"},
    {31, "MG"}, {50, "MS"}, {51, "MT"}, {15, "PA"}, {25, "PB"},
    {26, "PE"}, {22, "PI"}, {41, "PR"}, {33, "RJ"}, {24, "RN"},
    {11, "RO"}, {14, "RR"}, {43, "RS"}, {42, "SC"}, {28, "SE"},
    {35, "SP"}, {17, "TO"}
};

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

// Callback que coleta todos os códigos IBGE do país
int coletarTodosCodigos(int codigo, const char *nome, void *contexto) {
    (void)nome;
    ListaCodigos *lista = (ListaCodigos *)contexto;
    if (lista->total < MAX_MUNICIPIOS_BR) {
        lista->codigos[lista->total++] = codigo;
    }
    return 1;
}

// Comparador utilizado pelo qsort para ordenar municípios do sul para o norte (latitude crescente)
int compararPorLatitude(const void *a, const void *b) {
    const NoMunicipio *m1 = (const NoMunicipio *)a;
    const NoMunicipio *m2 = (const NoMunicipio *)b;
    if (m1->latitude < m2->latitude) return -1;
    if (m1->latitude > m2->latitude) return 1;
    return 0;
}

int main() {
    setbuf(stdout, NULL);

    static ListaCodigos lista = { .total = 0 };
    printf("A obter lista de codigos do IBGE...\n");
    
// Retentativa automática (até 5x) para contornar instabilidades temporárias na API
    IbgeStatus statusLista = IBGE_OK;
    for (int t = 0; t < 5; t++) {
        lista.total = 0;
        statusLista = ibgeListarMunicipios(coletarTodosCodigos, &lista);
        if (statusLista == IBGE_OK && lista.total > 0) {
            break;
        }
        printf("Servidor do IBGE instavel, tentando listar novamente (%d/5)...\n", t + 1);
        usleep(500000);
    }

    if (statusLista != IBGE_OK || lista.total == 0) {
        printf("Erro ao listar municipios.\n");
        return 1;
    }

    static NoMunicipio nos[MAX_MUNICIPIOS_BR];
    int n = 0;
    int falhas = 0;

    // Consulta coordenadas de todos os municípios brasileiros com até 5 tentativas por cidade
    printf("A carregar coordenadas de %d municipios do Brasil...\n", lista.total);
    for (int i = 0; i < lista.total; i++) {
        Municipio m;
        IbgeStatus st = IBGE_OK;
        int tentativas = 0;

        while (tentativas < 5) {
            st = ibgeBuscarMunicipio(lista.codigos[i], &m);
            if (st == IBGE_OK) {
                break;
            }
            tentativas++;
            usleep(200000);
        }

        if (st == IBGE_OK) {
            nos[n].codigo = m.codigo;
            strncpy(nos[n].nome, m.nome, sizeof(nos[n].nome) - 1);
            nos[n].nome[sizeof(nos[n].nome) - 1] = '\0';
            nos[n].latitude = m.latitude;
            nos[n].longitude = m.longitude;
            nos[n].ufCodigo = m.codigo / 100000;
            nos[n].totalVizinhos = 0;
            nos[n].vizinhosOutraUF = 0;
            n++;
        } else {
            falhas++;
        }

        if ((i + 1) % 500 == 0 || i + 1 == lista.total) {
            printf("Progresso: %d / %d municipios processados (falhas: %d)...\n", i + 1, lista.total, falhas);
        }
    }

    // Ordenação por latitude para otimizar a busca de pares vizinhos
    qsort(nos, n, sizeof(NoMunicipio), compararPorLatitude);

    // Contagem de arestas
    long totalArestas = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nos[j].latitude - nos[i].latitude > 0.2) {
                break;
            }
            double d = calcularDistanciaHaversine(
                nos[i].latitude, nos[i].longitude,
                nos[j].latitude, nos[j].longitude
            );
            if (d <= DISTANCIA_MAXIMA_KM) {
                nos[i].totalVizinhos++;
                nos[j].totalVizinhos++;
                totalArestas++;

                if (nos[i].ufCodigo != nos[j].ufCodigo) {
                    nos[i].vizinhosOutraUF++;
                    nos[j].vizinhosOutraUF++;
                }
            }
        }
    }

    printf("\n=== Questao 7: Municipio com Mais Vizinhos (<= %.0f km) por UF ===\n", DISTANCIA_MAXIMA_KM);
    printf("Total de municipios: %d (falhas de rede: %d) | Total de arestas no Brasil: %ld\n\n", n, falhas, totalArestas);
    printf("%-4s | %-28s | %-8s | %-10s | %-12s\n",
           "UF", "Municipio", "Codigo", "Vizinhos", "Outra UF");
    printf("-----+------------------------------+----------+------------+-------------\n");

    for (int u = 0; u < 27; u++) {
        int ufCod = UFS[u].codigo;
        int maxViz = -1;

        for (int i = 0; i < n; i++) {
            if (nos[i].ufCodigo == ufCod && nos[i].totalVizinhos > maxViz) {
                maxViz = nos[i].totalVizinhos;
            }
        }

        for (int i = 0; i < n; i++) {
            if (nos[i].ufCodigo == ufCod && nos[i].totalVizinhos == maxViz) {
                printf("%-4s | %-28s | %-8d | %-10d | %-12d\n",
                       UFS[u].sigla,
                       nos[i].nome,
                       nos[i].codigo,
                       nos[i].totalVizinhos,
                       nos[i].vizinhosOutraUF);
            }
        }
    }

    return 0;
}
