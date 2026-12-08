/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 07/12/2026
Objetivo    : construir uma arvore binaria de busca com os valores recebidos e imprimir seus elementos utilizando o percurso em largura (BFS), visitando os nodos nivel por nivel.
Dificuldade : interpretar o posfixo a partir do prefixo e infixo
Uso de IA   : Para verificacao de erros.
*/
#include <stdio.h>
#include <stdlib.h>

// estrutura de cada no da arvore
typedef struct no {
    int valor;
    struct nodo *esq;
    struct nodo *dir;
} No;

// insere um valor na arvore binaria de busca
No* inserir(No *raiz, int valor) {

    // se a posicao estiver vazia, cria um novo no
    if (raiz == NULL) {
        No *novo = malloc(sizeof(No));

        novo->valor = valor;
        novo->esq = NULL;
        novo->dir = NULL;

        return novo;
    }

    // valores menores vao para a esquerda
    if (valor < raiz->valor)
        raiz->esq = inserir(raiz->esq, valor);

    // valores maiores vao para a direita
    else
        raiz->dir = inserir(raiz->dir, valor);

    return raiz;
}

// percorre a arvore por nivel utilizando uma fila
void BFS(No *raiz) {

    // verifica se a arvore esta vazia
    if (raiz == NULL)
        return;

    // cria uma fila para armazenar os nos
    No *fila[500];
    int inicio = 0, fim = 0;

    // insere a raiz na fila
    fila[fim++] = raiz;

    // repete enquanto houver nos na fila
    while (inicio < fim) {

        // retira o primeiro no da fila
        No *atual = fila[inicio++];

        // imprime o valor do no atual
        printf("%d", atual->valor);

        // insere o filho esquerdo na fila, se existir
        if (atual->esq != NULL)
            fila[fim++] = atual->esq;

        // insere o filho direito na fila, se existir
        if (atual->dir != NULL)
            fila[fim++] = atual->dir;

        // imprime espaco se ainda houver elementos
        if (inicio < fim)
            printf(" ");
    }
}

int main() {

    int C, N, valor;

    // le a quantidade de casos de teste
    scanf("%d", &C);

    // executa cada caso de teste
    for (int i = 1; i <= C; i++) {

        // le a quantidade de nos da arvore
        scanf("%d", &N);

        // inicia a arvore vazia
        No *raiz = NULL;

        // le os valores e insere na arvore
        for (int j = 0; j < N; j++) {
            scanf("%d", &valor);
            raiz = inserir(raiz, valor);
        }

        // imprime o numero do caso
        printf("Case %d:\n", i);

        // realiza o percurso em largura
        BFS(raiz);

        // pula duas linhas para o proximo caso
        printf("\n\n");
    }

    return 0;
}
