#include <math.h>
#include <stdio.h>
#include "ibge_api.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define RAIO_TERRA_KM 6371.0

// Códigos IBGE configuráveis dos dois municípios comparados (padrão: Pau dos Ferros e Mossoró)
#define CODIGO_MUNICIPIO_1 2409407
#define CODIGO_MUNICIPIO_2 2408003

// Converte graus decimais para radianos 
static double grausParaRadianos(double graus) {
    return graus * (M_PI / 180.0);
}

// Fórmula de Haversine
static double calcularDistanciaHaversine(double lat1, double lon1, double lat2, double lon2) {
    double phi1 = grausParaRadianos(lat1);
    double lambda1 = grausParaRadianos(lon1);
    double phi2 = grausParaRadianos(lat2);
    double lambda2 = grausParaRadianos(lon2);

    double deltaPhi = phi2 - phi1;
    double deltaLambda = lambda2 - lambda1;

    double a = sin(deltaPhi / 2.0) * sin(deltaPhi / 2.0) +
               cos(phi1) * cos(phi2) *
               sin(deltaLambda / 2.0) * sin(deltaLambda / 2.0);

    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));

    return RAIO_TERRA_KM * c;
}

int main(void) {
    Municipio pauDosFerros;
    Municipio mossoro;
    IbgeStatus status;


    status = ibgeBuscarMunicipio(CODIGO_MUNICIPIO_1, &pauDosFerros);    // coordenadas geográficas do 1º município na API do IBGE
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar Pau dos Ferros: %s\n", ibgeStatusMensagem(status));
        return 1;
    }


    status = ibgeBuscarMunicipio(CODIGO_MUNICIPIO_2, &mossoro);   // coordenadas geográficas do 2º município na API do IBGE
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar Mossoro: %s\n", ibgeStatusMensagem(status));
        return 1;
    }

    double distancia = calcularDistanciaHaversine(
        pauDosFerros.latitude, pauDosFerros.longitude,
        mossoro.latitude, mossoro.longitude
    );

    printf("=== Municipio 1 ===\n");
    printf("Nome: %s (%s)\n", pauDosFerros.nome, pauDosFerros.uf);
    printf("Codigo IBGE: %d\n", pauDosFerros.codigo);
    printf("Latitude: %.6f\n", pauDosFerros.latitude);
    printf("Longitude: %.6f\n\n", pauDosFerros.longitude);

    printf("=== Municipio 2 ===\n");
    printf("Nome: %s (%s)\n", mossoro.nome, mossoro.uf);
    printf("Codigo IBGE: %d\n", mossoro.codigo);
    printf("Latitude: %.6f\n", mossoro.latitude);
    printf("Longitude: %.6f\n\n", mossoro.longitude);

    printf("Distancia entre %s e %s: %.2f km\n", pauDosFerros.nome, mossoro.nome, distancia);
    printf("Observacao: Este resultado representa a distancia de grande circulo (em linha reta sobre a superficie terrestre) e nao a distancia real de uma rota por rodovias.\n");

    return 0;
}
