#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cidades.h"

int main() {
    int Soma = 0;
    int NumTeste = 0;

    FILE *Resposta = fopen("Resultado.txt", "w");
    if (Resposta == NULL) {
        printf("Erro ao criar arquivo de resultado.\n");
        return 1;
    }

    Estrada *T1 = getEstrada("Teste02.txt");
    if (T1 == NULL) {
        fprintf(Resposta, "Erro: Estrada invalida ou arquivo nao encontrado.\n");
        fclose(Resposta);
        return 1;
    }

    double D1 = calcularMenorVizinhanca("Teste02.txt");
    char *C1 = cidadeMenorVizinhanca("Teste02.txt");

    if (T1->T == 10) Soma++;
    NumTeste++;

    if (T1->N == 2) Soma++;
    NumTeste++;

    if (D1 == 3.5) Soma++;
    NumTeste++;

    if (strcmp(C1, "Birnin_Zana") == 0) Soma++; // Nome igual ao arquivo
    NumTeste++;

    fprintf(Resposta,
        "\n\nATENCAO: Voce acertou %d de %d itens. Logo, em 1.50 pontos, sua nota foi %.2f.\n",
        Soma, NumTeste, 2.0 * (float)Soma / (float)NumTeste);

    printf("Teste finalizado! Resultado gravado em 'Resultado.txt'.\n");

    // Libera memória
    free(C1);
    Cidade *temp = T1->Inicio;
    while (temp != NULL) {
        Cidade *aux = temp;
        temp = temp->Proximo;
        free(aux);
    }
    free(T1);
    fclose(Resposta);

    return 0;
}
