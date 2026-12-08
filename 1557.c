/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 02/12/2026
Objetivo    : construir e imprimir uma matriz n x n com valores 2^(i+j), alocada dinamicamente, até ler 0.
Dificuldade : alocar/liberar a matriz, achar a largura do maior valor e formatar sem espaço no fim da linha.
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;

    // le as ordens das matrizes ate encontrar 0
    while (scanf("%d", &n) == 1 && n != 0) {
        int **mat;

        // alocacao dinamica das linhas
        mat = (int**) malloc(n * sizeof(int*));
        if (mat == NULL) {
            return 1;
        }

        // alocacao dinamica das colunas de cada linha
        for (int i = 0; i < n; i++) {
            mat[i] = (int*) malloc(n * sizeof(int));
            if (mat[i] == NULL) {
                return 1;
            }
        }

        // preenche a matriz: mat[i][j] = 2^(i+j)
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                mat[i][j] = 1 << (i + j);
            }
        }

        // calcula o maior valor da matriz
        int maior = 1 << (2 * n - 2);

        // calcula a quantidade de digitos do maior valor
        int T = 0;
        int temp = maior;
        do {
            T++;
            temp /= 10;
        } while (temp > 0);

        // imprime a matriz formatada
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                printf("%*d", T, mat[i][j]);

                // nao imprime espaco apos o ultimo elemento da linha
                if (j < n - 1) {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // linha em branco apos cada matriz
        printf("\n");

        // libera a memoria alocada
        for (int i = 0; i < n; i++) {
            free(mat[i]);
        }
        free(mat);
    }

    return 0;
}
