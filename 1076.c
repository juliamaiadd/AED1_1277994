/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 08/12/2026
Objetivo    : encontrar o menor caminho para desenhar todas as arestas de uma arvore, iniciando e terminando no mesmo vertice sem levantar a caneta
Dificuldade : entender a logica matematica de duplicar arestas que isolam quantidades impares de vertices de grau impar e implementar a dfs para contabilizar isso
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>

// numero maximo de vertices
#define max_v 50

// calcula a quantidade de vertices de grau impar na subarvore
int dfs(int adj[max_v][max_v], int grau[], int u, int pai, int num_vertices, int visitado[], int *extra) {
    // marca o vertice atual como visitado
    visitado[u] = 1;
    
    // se o grau do vertice for impar, a variavel comeca com 1, senao com 0
    int qtd_impar = grau[u] % 2;

    // percorre todos os possiveis vizinhos
    for (int v = 0; v < num_vertices; v++) {
        // verifica se existe aresta, se nao e o vertice pai e se o vizinho nao foi visitado
        if (adj[u][v] && v != pai && !visitado[v]) {
            
            // chama a funcao para o vizinho
            int sub = dfs(adj, grau, v, u, num_vertices, visitado, extra);
            
            // se a subarvore retornar uma quantidade impar de vertices impares precisa ser percorrida duas vezes
            if (sub % 2 == 1) {
                (*extra)++;
            }
            
            // soma a quantidade de impares da subarvore ao total do vertice atual
            qtd_impar += sub;
        }
    }
    
    // retorna o total de vertices impares encontrados nesta ramificacao
    return qtd_impar;
}

int main() {
    int t;
    // quantidade de casos de teste
    scanf("%d", &t);

    while (t--) {
        int inicio;
        // le o vertice de inicio
        scanf("%d", &inicio);

        int v, a;
        // le a quantidade de vertices e arestas
        scanf("%d %d", &v, &a);

        int adj[max_v][max_v] = {0};
        int grau[max_v] = {0};
        int visitado[max_v] = {0};
        int extra = 0;

        // le todas as arestas
        for (int i = 0; i < a; i++) {
            int u, w;
            scanf("%d %d", &u, &w);

            if (u == w){
                // se for um laco, conta 2 no grau
                grau[u] += 2;
            } else {
                // senao, conta 1 no grau de cada vertice
                grau[u]++;
                grau[w]++;
                // e marca a adjacencia na matriz
                adj[u][w] = 1;
                adj[w][u] = 1;
            }
        }

        // percorre todos os vertices para encontrar todos os componentes
        for (int i = 0; i < v; i++) {
            if (!visitado[i]) {
                // se nao foi visitado, inicia a busca a partir dele
                dfs(adj, grau, i, -1, v, visitado, &extra);
            }
        }

        // a resposta final e o total de arestas mais as arestas que precisaram ser duplicadas
        printf("%d\n", a + extra);
    }

    return 0;
}
