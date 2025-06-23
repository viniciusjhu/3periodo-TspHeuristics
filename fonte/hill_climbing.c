#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "hill_climbing.h"

// Deixar mais organizado o código, implementando as funções abaixo da função main
static double calcular_custo_total_rota(Instancia* instancia, int rota[]);
static void reverter_segmento(int rota[], int i, int j);

ResultadoHeuristica hill_climbing(Instancia* instancia) {
    clock_t inicio_relogio = clock();
    int num_cidades = instancia->num_cidades;
    int* melhor_rota = (int*) malloc(num_cidades * sizeof(int));

    // Gera rota inicial sequencial
    for (int i = 0; i < num_cidades; ++i) melhor_rota[i] = i;
    
    // Loop principal
    int houve_melhora = 1;
    while (houve_melhora) {
        houve_melhora = 0;
        for (int i = 0; i < num_cidades - 1; i++) {
            for (int j = i + 1; j < num_cidades; j++) {
                int i_prox = (i + 1);
                int j_prox = (j + 1) % num_cidades;
                
                // Evita inverter o último segmento com o primeiro
                if (j_prox == i) continue;

                double custo_antigo = instancia->matriz_distancias[melhor_rota[i]][melhor_rota[i_prox]] + instancia->matriz_distancias[melhor_rota[j]][melhor_rota[j_prox]];
                double custo_novo = instancia->matriz_distancias[melhor_rota[i]][melhor_rota[j]] + instancia->matriz_distancias[melhor_rota[i_prox]][melhor_rota[j_prox]];

                if (custo_novo < custo_antigo) {
                    reverter_segmento(melhor_rota, i + 1, j);
                    houve_melhora = 1;
                    goto recomecar_busca;
                }
            }
        }
    recomecar_busca:;
    }

    clock_t fim_relogio = clock();
    
    ResultadoHeuristica resultado;
    resultado.custo_final = calcular_custo_total_rota(instancia, melhor_rota);
    resultado.tempo_gasto = (double)(fim_relogio - inicio_relogio) / CLOCKS_PER_SEC;

    free(melhor_rota);
    return resultado;
}

// Implementação das funções auxiliares
static double calcular_custo_total_rota(Instancia* instancia, int rota[]) {
    double custo_total = 0.0;
    int num_cidades = instancia->num_cidades;
    for (int i = 0; i < num_cidades - 1; ++i) {
        custo_total += instancia->matriz_distancias[rota[i]][rota[i+1]];
    }
    custo_total += instancia->matriz_distancias[rota[num_cidades - 1]][rota[0]];
    return custo_total;
}

static void reverter_segmento(int rota[], int inicio, int fim) {
    while (inicio < fim) {
        int temp = rota[inicio];
        rota[inicio] = rota[fim];
        rota[fim] = temp;
        inicio++;
        fim--;
    }
}