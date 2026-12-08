/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 08/12/2026
Objetivo    : Implementar uma arvore binaria de busca que suporta inserção e remoção de caracteres, pesquisa de existência, e exibição dos elementos pelos percursos infixo, prefixo e posfixo.
Dificuldade : Remover elementos da arvore.
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// estrutura do no da arvore
typedef struct no {
    int valor;
    struct no *esquerda;
    struct no *direita;
} no;

// cria novo no com filhos nulos
no* criarNo(int valor) {
    no *novo = (no*) malloc(sizeof(no));
    novo->valor = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

// insere na arvore
no* inserir(no *raiz, int valor) {
    if (raiz == NULL) {
        return criarNo(valor);
    }

    if (valor < raiz->valor) {
        raiz->esquerda = inserir(raiz->esquerda, valor);
    } else {
        raiz->direita = inserir(raiz->direita, valor);
    }

    return raiz;
}

// verifica se um elemento esta na arvore
int pesquisar(no *raiz, int valor) {
    if (raiz == NULL) {
        return 0;
    }

    if (raiz->valor == valor) {
        return 1;
    }

    if (valor < raiz->valor) {
        return pesquisar(raiz->esquerda, valor);
    } else {
        return pesquisar(raiz->direita, valor);
    }
}

// remove um valor da arvore
no* remover(no *raiz, int valor) {
    if (raiz == NULL) {
        return NULL;
    }

    if (valor < raiz->valor) {
        raiz->esquerda = remover(raiz->esquerda, valor);
    } else if (valor > raiz->valor) {
        raiz->direita = remover(raiz->direita, valor);
    } else {
        // no sem filho esquerdo
        if (raiz->esquerda == NULL) {
            no *temp = raiz->direita;
            free(raiz);
            return temp;
        }

        // no sem filho direito
        if (raiz->direita == NULL) {
            no *temp = raiz->esquerda;
            free(raiz);
            return temp;
        }

        // no com dois filhos: usa o antecessor
        // antecessor = maior elemento da subarvore esquerda
        no *antecessor = raiz->esquerda;
        while (antecessor->direita != NULL) {
            antecessor = antecessor->direita;
        }

        // copia o valor do antecessor para o no atual
        raiz->valor = antecessor->valor;

        // remove o antecessor da subarvore esquerda
        raiz->esquerda = remover(raiz->esquerda, antecessor->valor);
    }

    return raiz;
}

// percurso prefixo
void prefixo(no *raiz, int *primeiro) {
    if (raiz == NULL) {
        return;
    }

    if (*primeiro) {
        printf("%d", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->valor);
    }

    prefixo(raiz->esquerda, primeiro);
    prefixo(raiz->direita, primeiro);
}

// percurso infixo
void infixo(no *raiz, int *primeiro) {
    if (raiz == NULL) {
        return;
    }

    infixo(raiz->esquerda, primeiro);

    if (*primeiro) {
        printf("%d", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->valor);
    }

    infixo(raiz->direita, primeiro);
}

// percurso posfixo
void posfixo(no *raiz, int *primeiro) {
    if (raiz == NULL) {
        return;
    }

    posfixo(raiz->esquerda, primeiro);
    posfixo(raiz->direita, primeiro);

    if (*primeiro) {
        printf("%d", raiz->valor);
        *primeiro = 0;
    } else {
        printf(" %d", raiz->valor);
    }
}

int main() {
    char comando[20];
    int valor;
    no *raiz = NULL;

    // le os comandos ate o fim do arquivo
    while (scanf("%s", comando) != EOF) {
        if (strcmp(comando, "I") == 0) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        } else if (strcmp(comando, "P") == 0) {
            scanf("%d", &valor);

            if (pesquisar(raiz, valor)) {
                printf("%d existe\n", valor);
            } else {
                printf("%d nao existe\n", valor);
            }
        } else if (strcmp(comando, "R") == 0) {
            scanf("%d", &valor);
            raiz = remover(raiz, valor);
        } else if (strcmp(comando, "INFIXA") == 0) {
            int primeiro = 1;
            infixo(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(comando, "PREFIXA") == 0) {
            int primeiro = 1;
            prefixo(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(comando, "POSFIXA") == 0) {
            int primeiro = 1;
            posfixo(raiz, &primeiro);
            printf("\n");
        }
    }

    return 0;
}
