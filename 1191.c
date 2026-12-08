/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 08/12/2026
Objetivo    : reconstruir uma arvore binaria a partir dos percursos prefixo e infixo e imprimir o percurso posfixo.
Dificuldade : controlar os indices dos subvetores na recursao para dividir corretamente as subarvores esquerda e direita usando a raiz.
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>
#include <string.h>

char prefixo[30];
char infixo[30];

// funcao recursiva que imprime o percurso posfixo
void imprimir_posfixo(int pre_ini, int pre_fim, int in_ini, int in_fim) {
    // caso base: subarvore vazia
    if (pre_ini > pre_fim) {
        return;
    }

    // a raiz da subarvore atual e o primeiro elemento do prefixo
    char raiz = prefixo[pre_ini];

    // encontra a posicao da raiz no percurso infixo
    int i = in_ini;
    while (infixo[i] != raiz) {
        i++;
    }

    // calcula o tamanho da subarvore esquerda
    int tam_esq = i - in_ini;

    // percorre a subarvore esquerda
    imprimir_posfixo(pre_ini + 1, pre_ini + tam_esq, in_ini, i - 1);

    // percorre a subarvore direita
    imprimir_posfixo(pre_ini + tam_esq + 1, pre_fim, i + 1, in_fim);

    // imprime a raiz depois das subarvores (posfixo)
    printf("%c", raiz);
}

int main() {
    // le os casos de teste ate o fim do arquivo 
    while (scanf("%s %s", prefixo, infixo) == 2) {
        int n = strlen(prefixo);

        // chama a funcao para o intervalo completo das strings
        imprimir_posfixo(0, n - 1, 0, n - 1);

        // quebra de linha apos cada caso
        printf("\n");
    }

    return 0;
}
