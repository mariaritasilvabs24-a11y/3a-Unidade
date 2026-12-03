#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "ibge_api.h"

#define RAIO_TERRA_KM 6371.0

#define PI 3.14159265358979323846

#define CODIGO_REFERENCIA 2409407 // Pau dos Ferros - RN

#define TOP_N 10  // quantidade de vizinhos mais próximos a exibir

#define MAX_CIDADES 1000 //capacidade máxima para armazenar municípios

// Associa cada município à sua distância calculada até a cidade de referência
typedef struct {
    Municipio municipio;
    double distancia;
} ParDistancia;

// Armazena os códigos IBGE filtrados durante a listagem
typedef struct {
    int codigos[MAX_CIDADES];
    int total;
} ListaCodigos;

double grausParaRadianos(double graus) {
    return graus * (PI / 180.0); // converte graus decimais para radianos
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

// Callback que filtra apenas os códigos IBGE
int coletarCodigosEstados(int codigo, const char *nome, void *contexto) {
    (void)nome;
    int uf = codigo / 100000; // 2 primeiros dígitos do código IBGE identificam a UF
    if (uf == 23 || uf == 24 || uf == 25) {
        ListaCodigos *lista = (ListaCodigos *)contexto;
        if (lista->total < MAX_CIDADES) {
            lista->codigos[lista->total++] = codigo;
        }
    }
    return 1;
}

// comparadora utilizada pelo qsort para ordenar da menor para a maior distância
int compararDistancia(const void *a, const void *b) {
    const ParDistancia *p1 = (const ParDistancia *)a;
    const ParDistancia *p2 = (const ParDistancia *)b;
    if (p1->distancia < p2->distancia) return -1;
    if (p1->distancia > p2->distancia) return 1;
    return 0;
}

int main() {
    Municipio ref;
    if (ibgeBuscarMunicipio(CODIGO_REFERENCIA, &ref) != IBGE_OK) {
        printf("Erro ao buscar cidade de referencia.\n");
        return 1;
    }

// Coleta os códigos de todos os municípios dos 3 estados 
    ListaCodigos lista = { .total = 0 };
    printf("Listando municipios do RN, PB e CE...\n");
    if (ibgeListarMunicipios(coletarCodigosEstados, &lista) != IBGE_OK) {
        printf("Erro ao listar municipios.\n");
        return 1;
    }

    ParDistancia pares[MAX_CIDADES];
    int qtdPares = 0;

    
// Consulta as coordenadas de cada município e calcula a distância até Pau dos Ferros
    printf("Consultando coordenadas de %d municipios (aguarde alguns segundos)...\n", lista.total);
    for (int i = 0; i < lista.total; i++) {
        if (lista.codigos[i] == CODIGO_REFERENCIA) continue; // ignora a própria cidade de referência

        Municipio m;
        if (ibgeBuscarMunicipio(lista.codigos[i], &m) == IBGE_OK) {
            pares[qtdPares].municipio = m;
            pares[qtdPares].distancia = calcularDistanciaHaversine(
                ref.latitude, ref.longitude, m.latitude, m.longitude
            );
            qtdPares++;
        }
    }

    qsort(pares, qtdPares, sizeof(ParDistancia), compararDistancia);

    printf("\n=== %d Cidades Mais Proximas de %s (%s) ===\n", TOP_N, ref.nome, ref.uf);
    int limite = (qtdPares < TOP_N) ? qtdPares : TOP_N;
    for (int i = 0; i < limite; i++) {
        printf("%2d. %-25s (%s) | IBGE: %d | %.2f km\n",
               i + 1,
               pares[i].municipio.nome,
               pares[i].municipio.uf,
               pares[i].municipio.codigo,
               pares[i].distancia);
    }

    return 0;
}
