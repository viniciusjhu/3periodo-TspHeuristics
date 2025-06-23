#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "algoritmo_evolutivo.h"

// --- Parâmetros do Algoritmo ---
#define TAMANHO_POPULACAO 200
#define NUMERO_GERACOES 5000 
#define TAXA_MUTACAO 0.05
#define TAMANHO_TORNEIO 5          // Tamanho do torneio para seleção

// --- Protótipos de Funções Auxiliares (static) ---
static int* criar_solucao_aleatoria(int num_cidades);
static double avaliar_solucao(Instancia* instancia, int* solucao);
static void mutacao(int* solucao, int num_cidades);
static void cruzamento(int* pai1, int* pai2, int* filho, int num_cidades);
// NOVA FUNÇÃO DE SELEÇÃO:
static int selecao_por_torneio(double* custos, int tamanho_pop);


// --- Função Principal do Algoritmo Evolutivo ---
ResultadoHeuristica algoritmo_evolutivo(Instancia* instancia) {
    clock_t inicio = clock();
    srand(time(NULL)); // Inicializa a semente do gerador aleatório

    int num_cidades = instancia->num_cidades;
    int** populacao = (int**) malloc(TAMANHO_POPULACAO * sizeof(int*));
    double* custos = (double*) malloc(TAMANHO_POPULACAO * sizeof(double));

    // 1. Inicializa a população
    for (int i = 0; i < TAMANHO_POPULACAO; i++) {
        populacao[i] = criar_solucao_aleatoria(num_cidades);
        custos[i] = avaliar_solucao(instancia, populacao[i]);
    }

    // 2. Loop principal de gerações
    for (int ger = 0; ger < NUMERO_GERACOES; ger++) {
        // Encontra o melhor indivíduo da geração atual para o elitismo
        int melhor_idx_geracao = 0;
        for (int i = 1; i < TAMANHO_POPULACAO; i++) {
            if (custos[i] < custos[melhor_idx_geracao]) {
                melhor_idx_geracao = i;
            }
        }

        // Prepara a nova população
        int** nova_populacao = (int**) malloc(TAMANHO_POPULACAO * sizeof(int*));
        
        // Elitismo: o melhor indivíduo passa diretamente para a próxima geração
        nova_populacao[0] = (int*) malloc(num_cidades * sizeof(int));
        for (int j = 0; j < num_cidades; j++) {
            nova_populacao[0][j] = populacao[melhor_idx_geracao][j];
        }

        // Cria os outros 99 indivíduos da nova população
        for (int i = 1; i < TAMANHO_POPULACAO; i++) {
            // MELHORIA APLICADA AQUI: Usa Seleção por Torneio em vez de aleatória
            int idx_pai1 = selecao_por_torneio(custos, TAMANHO_POPULACAO);
            int idx_pai2 = selecao_por_torneio(custos, TAMANHO_POPULACAO);
            
            nova_populacao[i] = (int*) malloc(num_cidades * sizeof(int));
            
            cruzamento(populacao[idx_pai1], populacao[idx_pai2], nova_populacao[i], num_cidades);

            if (((double)rand() / RAND_MAX) < TAXA_MUTACAO) {
                mutacao(nova_populacao[i], num_cidades);
            }
        }

        // Libera a memória da população antiga
        for (int i = 0; i < TAMANHO_POPULACAO; i++) {
            free(populacao[i]);
        }
        free(populacao);

        // A nova população se torna a população atual
        populacao = nova_populacao;
        
        // Avalia o custo de cada indivíduo na nova população
        for (int i = 0; i < TAMANHO_POPULACAO; i++) {
            custos[i] = avaliar_solucao(instancia, populacao[i]);
        }
    }

    // 3. Encontra a melhor solução final após todas as gerações
    int melhor_idx_final = 0;
    for (int i = 1; i < TAMANHO_POPULACAO; i++) {
        if (custos[i] < custos[melhor_idx_final]) {
            melhor_idx_final = i;
        }
    }

    ResultadoHeuristica resultado;
    resultado.custo_final = custos[melhor_idx_final];
    
    // Libera a memória da última população e do vetor de custos
    for (int i = 0; i < TAMANHO_POPULACAO; i++) {
        free(populacao[i]);
    }
    free(populacao);
    free(custos);

    clock_t fim = clock();
    resultado.tempo_gasto = (double)(fim - inicio) / CLOCKS_PER_SEC;

    return resultado;
}


// ----- Funções Auxiliares (Implementação) -----

static int selecao_por_torneio(double* custos, int tamanho_pop) {
    int melhor_idx = -1;
    
    for (int i = 0; i < TAMANHO_TORNEIO; ++i) {
        int idx_candidato = rand() % tamanho_pop;
        if (melhor_idx == -1 || custos[idx_candidato] < custos[melhor_idx]) {
            melhor_idx = idx_candidato;
        }
    }
    return melhor_idx;
}

static int* criar_solucao_aleatoria(int num_cidades) {
    int* solucao = (int*) malloc(num_cidades * sizeof(int));
    for (int i = 0; i < num_cidades; i++) solucao[i] = i;
    for (int i = num_cidades - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = solucao[i];
        solucao[i] = solucao[j];
        solucao[j] = temp;
    }
    return solucao;
}

static double avaliar_solucao(Instancia* instancia, int* solucao) {
    double custo = 0;
    for (int i = 0; i < instancia->num_cidades - 1; i++) {
        custo += instancia->matriz_distancias[solucao[i]][solucao[i + 1]];
    }
    custo += instancia->matriz_distancias[solucao[instancia->num_cidades - 1]][solucao[0]];
    return custo;
}

static void mutacao(int* solucao, int num_cidades) {
    int i = rand() % num_cidades;
    int j = rand() % num_cidades;
    int temp = solucao[i];
    solucao[i] = solucao[j];
    solucao[j] = temp;
}

static void cruzamento(int* pai1, int* pai2, int* filho, int num_cidades) {
    int corte = rand() % num_cidades;
    int* visitados = (int*) calloc(num_cidades, sizeof(int));

    for (int i = 0; i < corte; i++) {
        filho[i] = pai1[i];
        visitados[filho[i]] = 1;
    }

    int pos_filho = corte;
    for (int i = 0; i < num_cidades; i++) {
        if (!visitados[pai2[i]]) {
            filho[pos_filho++] = pai2[i];
        }
    }
    free(visitados);
}
