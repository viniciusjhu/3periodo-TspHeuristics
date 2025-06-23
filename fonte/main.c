/**
 * Implementação de algoritmos de heurísticas para resolver o Problema do Caixeiro Viajante (PCV).
 * Com a utilização de instâncias do TSPLIB para comparação dos algoritmos
 * 
 * Integrantes do Grupo:
 * 
 * - Carlos Augusto Regis lorim (2024.1.08.004)
 * - Gabriel Ramirez Cardoso Rodrigues (2024.1.08.033)
 * - João Pedro Pereira de Freitas (2024.2.08.029 )
 * - Thalles Henrique Gonzaga Rosa Pereira (2024.2.08.002)
 * - Vinicius Ribeiro da Silva do Carmo (2023.2.08.003)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#include "instancia.h"
#include "hill_climbing.h"
#include "algoritmo_evolutivo.h"

typedef enum { TIPO_DESCONHECIDO, TIPO_COORDENADAS, TIPO_MATRIZ_EXPLICITA } TipoFormato;

void exibir_menu();
Instancia* carregar_instancia(const char* nome_arquivo);
void liberar_instancia(Instancia* instancia);
void executar_para_todas_instancias(int escolha_algoritmo);

int main() {
    int escolha = 0;
    do {
        exibir_menu();
        if (scanf("%d", &escolha) != 1) {
            printf("Entrada invalida. Por favor, insira um numero.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            escolha = -1;
        }

        switch (escolha) {
            case 1:
            case 2:
                executar_para_todas_instancias(escolha);
                break;
            case 0:
                printf("Encerrando o programa.\n");
                break;
            default:
                if (escolha != -1) printf("Opcao invalida! Tente novamente.\n\n");
                break;
        }
    } while (escolha != 0);

    return 0;
}

void exibir_menu() {
    printf("\n=======================================================\n");
    printf("  Trabalho Pratico 4 - Heuristicas para o PCV\n");
    printf("=======================================================\n");
    printf("Escolha o algoritmo para executar em todas as instancias:\n");
    printf("1. Hill Climbing (Busca Local)\n");
    printf("2. Algoritmo Evolutivo\n");
    printf("0. Sair\n");
    printf("-------------------------------------------------------\n");
    printf("Sua escolha: ");
}

void executar_para_todas_instancias(int escolha_algoritmo) {
    const char* lista_path = "instancias/lista_instancias.txt";
    FILE* f_lista = fopen(lista_path, "r");
    if (!f_lista) {
        perror("Erro ao abrir o arquivo 'instancias/lista_instancias.txt'");
        return;
    }

    char nome_arquivo_resultado[50];
    sprintf(nome_arquivo_resultado, "resultados_%s.txt", (escolha_algoritmo == 1 ? "hill_climbing" : "evolutivo"));
    
    FILE* f_resultado = fopen(nome_arquivo_resultado, "w");
    if(!f_resultado) {
        perror("Erro ao criar o arquivo de resultados");
        fclose(f_lista);
        return;
    }
    
    fprintf(f_resultado, "Resultados para: %s\n", (escolha_algoritmo == 1 ? "Hill Climbing" : "Algoritmo Evolutivo"));
    fprintf(f_resultado, "--------------------------------------------------------\n");
    fprintf(f_resultado, "%-25s | %-15s | %-15s\n", "Instancia", "Custo Final", "Tempo (s)");
    fprintf(f_resultado, "--------------------------------------------------------\n");

    printf("\nExecutando. Os resultados serao salvos em '%s'\n", nome_arquivo_resultado);

    char buffer_instancia[256];
    while (fgets(buffer_instancia, sizeof(buffer_instancia), f_lista)) {
        buffer_instancia[strcspn(buffer_instancia, "\r\n")] = 0;
        if (strlen(buffer_instancia) == 0) continue;

        printf("Processando: %s...\n", buffer_instancia);

        Instancia* inst = carregar_instancia(buffer_instancia);
        if (inst) {
            ResultadoHeuristica res;
            if (escolha_algoritmo == 1) res = hill_climbing(inst);
            else res = algoritmo_evolutivo(inst);
            fprintf(f_resultado, "%-25s | %-15.2f | %-15.6f\n", inst->nome, res.custo_final, res.tempo_gasto);
            liberar_instancia(inst);
        } else {
             fprintf(stderr, " >> FALHA ao carregar a instancia: %s. Pulando.\n", buffer_instancia);
             fprintf(f_resultado, "%-25s | %-15s | %-15s\n", buffer_instancia, "FALHA", "N/A");
        }
    }
    
    fprintf(f_resultado, "--------------------------------------------------------\n");
    printf("\nProcesso concluido com sucesso!\n");
    
    fclose(f_lista);
    fclose(f_resultado);
}

Instancia* carregar_instancia(const char* nome_arquivo) {
    FILE* arquivo = fopen(nome_arquivo, "r");
    if (!arquivo) return NULL;

    Instancia* instancia = (Instancia*) calloc(1, sizeof(Instancia));
    char buffer[256];
    int dimensao = 0;
    TipoFormato formato = TIPO_DESCONHECIDO;

    const char *last_slash = strrchr(nome_arquivo, '/');
    strcpy(instancia->nome, last_slash ? last_slash + 1 : nome_arquivo);

    while (fgets(buffer, sizeof(buffer), arquivo) != NULL) {
        if (strstr(buffer, "DIMENSION")) {
            char* p = strchr(buffer, ':');
            if (p) sscanf(p + 1, "%d", &dimensao);
        }
        if (strstr(buffer, "EDGE_WEIGHT_TYPE")) {
            if (strstr(buffer, "EUC_2D") || strstr(buffer, "ATT")) formato = TIPO_COORDENADAS;
            if (strstr(buffer, "EXPLICIT")) formato = TIPO_MATRIZ_EXPLICITA;
        }
        if (strstr(buffer, "NODE_COORD_SECTION") || strstr(buffer, "EDGE_WEIGHT_SECTION")) break;
    }
    
    if (dimensao <= 0 || formato == TIPO_DESCONHECIDO) {
        fclose(arquivo);
        free(instancia);
        return NULL;
    }
    instancia->num_cidades = dimensao;
    instancia->matriz_distancias = (double**) malloc(dimensao * sizeof(double*));
    for (int i = 0; i < dimensao; i++) {
        instancia->matriz_distancias[i] = (double*) calloc(dimensao, sizeof(double));
    }

    if (formato == TIPO_COORDENADAS) {
        double (*coords)[2] = malloc(dimensao * sizeof(*coords));
        for (int i = 0; i < dimensao; ++i) {
            int id;
            if (fscanf(arquivo, "%d %lf %lf", &id, &coords[i][0], &coords[i][1]) != 3) break;
        }
        for (int i = 0; i < dimensao; ++i) {
            for (int j = i + 1; j < dimensao; ++j) {
                double dx = coords[i][0] - coords[j][0];
                double dy = coords[i][1] - coords[j][1];
                instancia->matriz_distancias[i][j] = round(sqrt(dx*dx + dy*dy));
                instancia->matriz_distancias[j][i] = instancia->matriz_distancias[i][j];
            }
        }
        free(coords);
    } else if (formato == TIPO_MATRIZ_EXPLICITA) {
        for (int i = 0; i < dimensao; ++i) {
            for (int j = i + 1; j < dimensao; ++j) {
                if (fscanf(arquivo, "%lf", &instancia->matriz_distancias[i][j]) != 1) break;
                instancia->matriz_distancias[j][i] = instancia->matriz_distancias[i][j];
            }
        }
    }

    fclose(arquivo);
    return instancia;
}

void liberar_instancia(Instancia* instancia) {
    if (instancia) {
        if (instancia->matriz_distancias) {
            for (int i = 0; i < instancia->num_cidades; ++i) {
                free(instancia->matriz_distancias[i]);
            }
            free(instancia->matriz_distancias);
        }
        free(instancia);
    }
}