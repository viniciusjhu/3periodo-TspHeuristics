#ifndef INSTANCIA_H
#define INSTANCIA_H

// Estrutura que representa uma instância do problema
typedef struct {
    char nome[100];               // Nome do arquivo da instância
    int num_cidades;              // Quantidade de cidades
    double** matriz_distancias;   // Matriz de distâncias
} Instancia;

// Estrutura para armazenar os resultados de uma heurística
typedef struct {
    double custo_final;           // Custo final da solução
    double tempo_gasto;           // Tempo gasto (em segundos)
} ResultadoHeuristica;

#endif