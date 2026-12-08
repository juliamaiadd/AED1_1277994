/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 08/12/2026
Objetivo    : contar quantos diamantes <> podem ser extraídos, ignorando os pontos . e usando uma pilha para casar cada > com o < mais recente disponível.
Dificuldade : perceber que a ordem de fechamento é LIFO, ou seja, cada > fecha o último < que ainda não foi usado.
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>

int main() {
    int n;
    scanf("%d", &n);

    for (int caso = 0; caso < n; caso++) {
        char s[1001];
        scanf("%s", s);

        char pilha[1001];
        int topo = 0;
        int diamantes = 0;

        for (int i = 0; s[i] != '\0'; i++) {
            if (s[i] == '<') {
                // empilha a abertura
                pilha[topo++] = '<';
            } else if (s[i] == '>') {
                // se existe uma abertura disponivel, forma um diamante
                if (topo > 0) {
                    topo--;
                    diamantes++;
                }
            }
            // pontos sao ignorados
        }

        printf("%d\n", diamantes);
    }

    return 0;
}
