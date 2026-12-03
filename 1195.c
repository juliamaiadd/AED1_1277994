/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 30/11/2026
Objetivo    : Construir uma árvore binária de busca a partir de uma sequência de números distintos e imprimir seus percursos prefixo, infixo e posfixo para cada caso de teste.
Dificuldade : implementar os 3 percursos(prefixo, infixo e porfixo)
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>
#include <stdlib.h>

/* estrutura do no da arvore binaria de busca */
typedef struct no {
    int valor;
    struct no *esquerda;
    struct no *direita;
} no;

/* cria um novo no com o valor informado e filhos nulos */
no *criar_no(int valor) {
    no *novo = (no *) malloc(sizeof(no));
    novo->valor = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

/* insere um valor na arvore binaria de busca de forma recursiva
   se a raiz for nula, cria o no; caso contrario, compara e desce */
no *inserir(no *raiz, int valor) {
    if (raiz == NULL) {
        return criar_no(valor);
    }
    if (valor < raiz->valor) {
        raiz->esquerda = inserir(raiz->esquerda, valor);
    } else {
        raiz->direita = inserir(raiz->direita, valor);
    }
    return raiz;
}

/* percurso prefixo: raiz, esquerda, direita
   o parametro primeiro controla se devemos imprimir espaco antes */
void prefixo(no *raiz, int *primeiro) {
    if (raiz == NULL) return;
    if (*primeiro) {
        printf("%d", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->valor);
    }
    prefixo(raiz->esquerda, primeiro);
    prefixo(raiz->direita, primeiro);
}

/* percurso infixo: esquerda, raiz, direita
   imprime os valores em ordem crescente */
void infixo(no *raiz, int *primeiro) {
    if (raiz == NULL) return;
    infixo(raiz->esquerda, primeiro);
    if (*primeiro) {
        printf("%d", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->valor);
    }
    infixo(raiz->direita, primeiro);
}

/* percurso posfixo: esquerda, direita, raiz */
void posfixo(no *raiz, int *primeiro) {
    if (raiz == NULL) return;
    posfixo(raiz->esquerda, primeiro);
    posfixo(raiz->direita, primeiro);
    if (*primeiro) {
        printf("%d", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->valor);
    }
}

/* libera toda a memoria alocada para a arvore */
void liberar(no *raiz) {
    if (raiz == NULL) return;
    liberar(raiz->esquerda);
    liberar(raiz->direita);
    free(raiz);
}

int main() {
    int c;          /* numero de casos de teste */
    int caso = 1;   /* contador do caso atual */
    int n;          /* quantidade de numeros de cada arvore */
    int i;
    int valor;
    no *raiz;
    int primeiro;   /* flag usada para controlar o espaco entre elementos */

    scanf("%d", &c);

    while (c > 0) {
        scanf("%d", &n);

        raiz = NULL;

        /* le os n valores e insere cada um na arvore */
        for (i = 0; i < n; i++) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        }

        printf("Case %d:\n", caso);

        /* imprime o percurso prefixo */
        primeiro = 1;
        printf("Pre.:");
        if (raiz != NULL) {
            printf(" ");
            prefixo(raiz, &primeiro);
        }
        printf("\n");

        /* imprime o percurso infixo */
        primeiro = 1;
        printf("In..:");
        if (raiz != NULL) {
            printf(" ");
            infixo(raiz, &primeiro);
        }
        printf("\n");

        /* imprime o percurso posfixo */
        primeiro = 1;
        printf("Post:");
        if (raiz != NULL) {
            printf(" ");
            posfixo(raiz, &primeiro);
        }
        printf("\n");

        /* linha em branco apos cada caso de teste (inclusive o ultimo) */
        printf("\n");

        liberar(raiz);

        caso++;
        c--;
    }

    return 0;
}
