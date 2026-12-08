/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548
Data        : 08/12/2026
Objetivo    : contar quantos alunos permanecem na mesma posição depois de ordenar a fila pelas notas em ordem decrescente.
Dificuldade : comparar a fila original com a fila ordenada posição por posição. como as notas são distintas, basta copiar o vetor, ordenar decrescentemente e contar quantas posições não mudaram.
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    while (n--) {
        int m;
        scanf("%d", &m);

        int original[1000];
        int ordenado[1000];

        for (int i = 0; i < m; i++) {
            scanf("%d", &original[i]);
            ordenado[i] = original[i];
        }

        // ordena as notas em ordem decrescente usando bubble sort
        for (int i = 0; i < m - 1; i++) {
            for (int j = 0; j < m - 1 - i; j++) {
                if (ordenado[j] < ordenado[j + 1]) {
                    // troca os elementos
                    int temp = ordenado[j];
                    ordenado[j] = ordenado[j + 1];
                    ordenado[j + 1] = temp;
                }
            }
        }

        int iguais = 0;

        // conta quantos alunos ficaram na mesma posicao
        for (int i = 0; i < m; i++) {
            if (original[i] == ordenado[i]) {
                iguais++;
            }
        }

        printf("%d\n", iguais);
    }

    return 0;
}
