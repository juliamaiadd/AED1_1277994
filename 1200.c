/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 02/12/2026
Objetivo    : Implementar uma arvore binaria de pesquisa que suporta inserção de caracteres, pesquisa de existência, e exibição dos elementos pelos percursos infixo, prefixo e posfixo.
Dificuldade : Pesquisar elementos na arvore.
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// estrutura do no da arvore
typedef struct no{
    char valor;
    struct no* esquerda;
    struct no* direita;
} no;

// cria um novo no com filhos nulos
no* criarNo(char valor){
    no* novo = (no*) malloc(sizeof(no)); //alocação dinamica
    novo->valor = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

// insere na arvore
no* inserir(no* raiz, char valor){
    if(raiz == NULL){
        return criarNo(valor);
    }
    
    if(valor < raiz->valor){
        raiz->esquerda = inserir(raiz->esquerda, valor);
    }else {
        raiz->direita = inserir(raiz->direita, valor);
    }
    
    return raiz;
}

// verifica se um elemento esta na raiz
int pesquisar(no* raiz, char valor){
    if(raiz == NULL){
        return 0;
    }
    
    if(raiz->valor == valor){
        return 1;
    }
    
    if(valor < raiz->valor){
        return pesquisar(raiz->esquerda, valor);
    } else{
        return pesquisar(raiz->direita, valor);
    }
}

// percurso prefixo
void prefixo(no* raiz, int *primeiro){
    if(raiz == NULL){
        return;
    }
    if (*primeiro){
        printf("%c", raiz->valor);
        *primeiro = 0;
    } else{
        printf(" %c", raiz->valor);
    }
    prefixo (raiz->esquerda, primeiro);
    prefixo (raiz->direita, primeiro);
}

// percurso infixo
void infixo(no* raiz, int *primeiro){
    if(raiz == NULL){
        return;
    }
    infixo(raiz->esquerda, primeiro);
    if (*primeiro){
        printf("%c", raiz->valor);
        *primeiro = 0;
    } else{
        printf(" %c", raiz->valor);
    }
    infixo(raiz->direita, primeiro);
}

// percurso posfixo
void posfixo(no* raiz, int *primeiro){
    if(raiz == NULL){
        return;
    }
    posfixo(raiz->esquerda, primeiro);
    posfixo(raiz->direita, primeiro);
    if (*primeiro){
        printf("%c", raiz->valor);
        *primeiro = 0;
    } else{
        printf(" %c", raiz->valor);
    }
}
 
int main() {
    no* raiz = NULL;
    char comando[10];
    int valor;
    
     while (scanf("%19s", comando) == 1) {
        if (strcmp(comando, "I") == 0) {
            scanf(" %c", &valor);          // espaço antes de %c consome whitespace
            raiz = inserir(raiz, valor);
        }
        else if (strcmp(comando, "P") == 0) {
            scanf(" %c", &valor);
            if (pesquisar(raiz, valor))
                printf("%c existe\n", valor);
            else
                printf("%c nao existe\n", valor);
        }
        else if (strcmp(comando, "INFIXA") == 0) {
            int primeiro = 1;
            infixo(raiz, &primeiro);
            printf("\n");
        }
        else if (strcmp(comando, "PREFIXA") == 0) {
            int primeiro = 1;
            prefixo(raiz, &primeiro);
            printf("\n");
        }
        else if (strcmp(comando, "POSFIXA") == 0) {
            int primeiro = 1;
            posfixo(raiz, &primeiro);
            printf("\n");
        }
    }

    return 0;
}
