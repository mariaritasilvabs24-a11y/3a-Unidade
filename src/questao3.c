#include <math.h>
#include <stdio.h>
#include "ibge_api.h"

#define RAIO_TERRA_KM 6371.0

#define PI 3.14159265358979323846

#define CODIGO_PAU_DOS_FERROS 2409407

#define CODIGO_MOSSORO 2408003

#define RAIO_MAXIMO_KM 100.0

#define MAX_CIDADES_RN 250 // Capacidade para armazenar os 167 municípios do RN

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
    Municipio pf, mossoro;
    if (ibgeBuscarMunicipio(CODIGO_PAU_DOS_FERROS, &pf) != IBGE_OK ||
        ibgeBuscarMunicipio(CODIGO_MOSSORO, &mossoro) != IBGE_OK) {
        printf("Erro ao buscar Pau dos Ferros ou Mossoro.\n");
        return 1;
    }

    ListaCodigos lista = { .total = 0 }; // Coleta todos os códigos IBGE do RN
    ibgeListarMunicipios(coletarCodigosRN, &lista);

    printf("=== Municipios do RN a ate %.0f km de Mossoro E Pau dos Ferros ===\n\n", RAIO_MAXIMO_KM);
    int encontrados = 0;
    

    // distância <= 100 km simultaneamente para as duas cidades
    for (int i = 0; i < lista.total; i++) {
        Municipio m;
        if (ibgeBuscarMunicipio(lista.codigos[i], &m) == IBGE_OK) {
            double distMossoro = calcularDistanciaHaversine(
                mossoro.latitude, mossoro.longitude, m.latitude, m.longitude
            );
            double distPF = calcularDistanciaHaversine(
                pf.latitude, pf.longitude, m.latitude, m.longitude
            );

            if (distMossoro <= RAIO_MAXIMO_KM && distPF <= RAIO_MAXIMO_KM) {
                encontrados++;
                printf("%-25s | Mossoro: %6.2f km | Pau dos Ferros: %6.2f km\n",
                       m.nome, distMossoro, distPF);
            }
        }
    }

    printf("\nQuantidade total de municipios encontrados: %d\n", encontrados);
    return 0;
}
