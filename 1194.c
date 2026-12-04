/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 30/11/2026
Objetivo    : Reconstruir o percurso posfixo de uma árvore binária a partir dos seus percursos prefixo e infixo.
Dificuldade : interpretar o posfixo a partir do prefixo e infixo
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>
#include <string.h>

#define MAX 60

char prefixo[MAX];
char infixo[MAX];

/* funcao recursiva que imprime o percurso posfixo
pre_ini - indice inicial no vetor prefixo
in_ini  - indice inicial no vetor infixo */
void posfixo(int pre_ini, int in_ini, int n){
    int p; // indice raiz no infixo
    int esq;

    if (n <= 0){
        return;
    }

    // raiz e o primeiro elemento no prefixo
    char raiz = prefixo[pre_ini];

    p = in_ini;
    while (infixo[p] != raiz){
        p++;
    }

    // tamanho da subarvore esquerda
    esq = p - in_ini; 
    
    // processa subarvore esquerda
    posfixo (pre_ini + 1, in_ini, esq);

    //processa subarvore direita
    posfixo (pre_ini + 1 + esq, p + 1, n- 1 - esq);

    // imprime a raiz
    putchar (raiz);
}

int main() {
    int c; // casos teste 
    int n; // tamanho da arvore
    int i;

    scanf("%d", &c);

    for (i = 0; i < c; i++) {
        scanf ("%d %s %s", &n, prefixo, infixo);

        posfixo (0, 0, n);

        printf ("\n");
    }

    return 0;
}
