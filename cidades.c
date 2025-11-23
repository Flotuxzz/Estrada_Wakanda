#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cidades.h"

// Função para criar a estrutura Estrada lendo o arquivo
Estrada *getEstrada(const char *nomeArquivo) {
    FILE *arq = fopen(nomeArquivo, "r");
    if (arq == NULL) {
        return NULL; // não conseguiu abrir o arquivo
    }

    Estrada *E = (Estrada*) malloc(sizeof(Estrada));
    if (E == NULL) {
        fclose(arq);
        return NULL;
    }

    fscanf(arq, "%d", &E->T); // comprimento total
    fscanf(arq, "%d", &E->N); // número de cidades

    // Verifica restrições
    if (E->T < 3 || E->T > 1000000 || E->N < 2 || E->N > 10000) {
        fclose(arq);
        free(E);
        return NULL;
    }

    // Cria a lista de cidades
    Cidade *inicio = NULL;
    Cidade *anterior = NULL;

    for (int i = 0; i < E->N; i++) {
        Cidade *nova = (Cidade*) malloc(sizeof(Cidade));
        if (nova == NULL) {
            fclose(arq);
            free(E);
            return NULL;
        }

        fscanf(arq, "%d %s", &nova->Posicao, nova->Nome);

        // Verifica se a posição é válida
        if (nova->Posicao <= 0 || nova->Posicao >= E->T) {
            fclose(arq);
            free(nova);
            free(E);
            return NULL;
        }

        nova->Proximo = NULL;

        if (inicio == NULL)
            inicio = nova;
        else
            anterior->Proximo = nova;

        anterior = nova;
    }

    fclose(arq);
    E->Inicio = inicio;
    return E;
}

// Função que calcula a menor vizinhança entre as cidades
double calcularMenorVizinhanca(const char *nomeArquivo) {
    Estrada *E = getEstrada(nomeArquivo);
    if (E == NULL)
        return -1.0;

    // Guardar posição no vetor
    int n = E->N;
    int *pos = (int*) malloc(n * sizeof(int));

    Cidade *temp = E->Inicio;
    for (int i = 0; i < n; i++) {
        pos[i] = temp->Posicao;
        temp = temp->Proximo;
    }

    // Ordena as posições
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (pos[i] > pos[j]) {
                int aux = pos[i];
                pos[i] = pos[j];
                pos[j] = aux;
            }
        }
    }

    double menor = 9999999.0;

    for (int i = 0; i < n; i++) {
        double esquerda, direita;

        if (i == 0) {
            // Primeira cidade
            esquerda = pos[i] - 0;
            direita = (pos[i + 1] - pos[i]) / 2.0;
        } else if (i == n - 1) {
            // Última cidade
            esquerda = (pos[i] - pos[i - 1]) / 2.0;
            direita = E->T - pos[i];
        } else {
            esquerda = (pos[i] - pos[i - 1]) / 2.0;
            direita = (pos[i + 1] - pos[i]) / 2.0;
        }

        double vizinhanca = esquerda + direita;
        if (vizinhanca < menor)
            menor = vizinhanca;
    }

    free(pos);
    return menor;
}

// Função que retorna o nome da cidade com menor vizinhança
char *cidadeMenorVizinhanca(const char *nomeArquivo) {
    Estrada *E = getEstrada(nomeArquivo);
    if (E == NULL)
        return NULL;

    int n = E->N;
    int *pos = (int*) malloc(n * sizeof(int));
    char nomes[n][256];

    Cidade *temp = E->Inicio;
    for (int i = 0; i < n; i++) {
        pos[i] = temp->Posicao;
        strcpy(nomes[i], temp->Nome);
        temp = temp->Proximo;
    }

    // Ordena as cidades por posição
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (pos[i] > pos[j]) {
                int aux = pos[i];
                pos[i] = pos[j];
                char tempNome[256];
                strcpy(tempNome, nomes[i]);
                strcpy(nomes[i], nomes[j]);
                strcpy(nomes[j], tempNome);
            }
        }
    }

    double menor = 9999999.0;
    int indiceMenor = 0;

    for (int i = 0; i < n; i++) {
        double esquerda, direita;

        if (i == 0) {
            esquerda = pos[i] - 0;
            direita = (pos[i + 1] - pos[i]) / 2.0;
        } else if (i == n - 1) {
            esquerda = (pos[i] - pos[i - 1]) / 2.0;
            direita = E->T - pos[i];
        } else {
            esquerda = (pos[i] - pos[i - 1]) / 2.0;
            direita = (pos[i + 1] - pos[i]) / 2.0;
        }

        double vizinhanca = esquerda + direita;
        if (vizinhanca < menor) {
            menor = vizinhanca;
            indiceMenor = i;
        }
    }

    char *resultado = (char*) malloc(strlen(nomes[indiceMenor]) + 1);
    strcpy(resultado, nomes[indiceMenor]);

    free(pos);
    return resultado;
}
