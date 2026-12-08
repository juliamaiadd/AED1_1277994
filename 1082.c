/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 07/12/2026
Objetivo    : identificar e imprimir todos os componentes conexos de um grafo
Dificuldade : adaptar o algoritmo dfs e manter a ordem alfabetica na saida
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>

// numero maximo de vertices possiveis
#define max_v 26

// funcao dfs baseada no codigo fornecido
void dfs(int grafo[max_v][max_v], int v, int visitado[], int num_vertices, int id_componente) {
    
    // marca o vertice com o id do componente atual para saber a qual grupo ele pertence
    visitado[v] = id_componente;

    // percorre os vizinhos
    for (int i = 0; i < num_vertices; i++) {
        
        // se ha uma ligacao e o vizinho ainda nao foi visitado
        if (grafo[v][i] == 1 && !visitado[i]) {
            
            // chama a dfs recursivamente para o vizinho
            dfs(grafo, i, visitado, num_vertices, id_componente);
        }
    }
}

int main() {
    int n;
    // quantidade de casos de teste
    if (scanf("%d", &n) != 1) return 0;

    // loop para processar cada caso de teste
    for (int caso = 1; caso <= n; caso++) {
        int v, e;
        
        // quantidade de vertices e de arestas
        scanf("%d %d", &v, &e);

        // inicializa a matriz de adjacencia (grafo) com 0
        int grafo[max_v][max_v] = {0};
        
        // inicializa o vetor de visitados com 0
        int visitado[max_v] = {0};

        // le as arestas
        for (int i = 0; i < e; i++) {
            char u, w;
            // le os dois vertices que formam a aresta
            scanf(" %c %c", &u, &w);
            
            // converte as letras ('a' a 'z') para indices numericos (0 a 25)
            int idx_u = u - 'a';
            int idx_w = w - 'a';
            
            // marca a aresta na matriz em ambas as direcoes (grafo nao direcionado)
            grafo[idx_u][idx_w] = 1;
            grafo[idx_w][idx_u] = 1;
        }

        // imprime o cabecalho do caso de teste
        printf("Case #%d:\n", caso);

        int num_componentes = 0;

        // percorre todos os vertices para encontrar os componentes conexos
        for (int i = 0; i < v; i++) {
            
            // se o vertice nao foi visitado, encontramos um novo componente
            if (!visitado[i]) {
                num_componentes++;
                
                // chama a dfs para visitar todos os vertices conectados a este
                dfs(grafo, i, visitado, v, num_componentes);

                // percorre todos os vertices para imprimi-los
                for (int j = 0; j < v; j++) {
                    // se o vertice pertence ao componente que acabamos de visitar
                    if (visitado[j] == num_componentes) {
                        // imprime a letra do vertice 
                        printf("%c,", j + 'a');
                    }
                }
                // quebra de linha apos imprimir todos os vertices do componente
                printf("\n");
            }
        }

        // imprime a quantidade total de componentes conexos do caso
        printf("%d connected components\n\n", num_componentes);
    }

    return 0;
}
