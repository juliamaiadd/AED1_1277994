/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1162
Data        : 08/12/2026
Objetivo    : calcular o número mínimo de trocas entre vagões adjacentes para ordenar o trem. Esse valor é exatamente a quantidade de inversões da permutação.
Dificuldade : perceber que cada troca adjacente corrige apenas uma inversão, então o mínimo de trocas é o número de pares (i, j) com i < j e v[i] > v[j].
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    while (n--) {
        int l;
        scanf("%d", &l);

        int v[50];
        for (int i = 0; i < l; i++) {
            scanf("%d", &v[i]);
        }

        int trocas = 0;

        // conta as inversoes da permutacao
        for (int i = 0; i < l; i++) {
            for (int j = i + 1; j < l; j++) {
                if (v[i] > v[j]) {
                    trocas++;
                }
            }
        }

        printf("Optimal train swapping takes %d swaps.\n", trocas);
    }

    return 0;
}
