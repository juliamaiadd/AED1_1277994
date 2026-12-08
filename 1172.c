/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 02/12/2026
Objetivo    : ler 10 inteiros, substituir todos os valores nulos ou negativos por 1 e imprimir o vetor no formato X[i] = x, usando apenas ponteiros e aritmética de ponteiros, sem usar colchetes.
Dificuldade : manipular corretamente os ponteiros para leitura, acesso, modificação e impressão dos elementos, sem recorrer à sintaxe de índice []
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>
#include <stdlib.h>

int main() {
    int *v = (int*) malloc(10 * sizeof(int));
    int *p;
    int i;

    if (v == NULL) {
        return 1;
    }

    // le os 10 valores usando apenas aritmetica de ponteiros
    for (i = 0; i < 10; i++) {
        scanf("%d", v + i);
    }

    // substitui valores nulos e negativos por 1
    for (p = v; p < v + 10; p++) {
        if (*p <= 0) {
            *p = 1;
        }
    }

    // mostra o vetor usando ponteiros
    for (i = 0; i < 10; i++) {
        printf("X[%d] = %d\n", i, *(v + i));
    }

    free(v);
    return 0;
}
