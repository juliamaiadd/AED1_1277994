/* 
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Julia Maia de Deus
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 08/12/2026
Objetivo    : calcular o custo minimo de pedagio para o veiculo ir da cidade onde quebrou (k) ate o destino (c-1), respeitando a regra de que ao entrar na rota de servico ele deve seguir a rota ate o fim.
Dificuldade : garantir que o caminho ate a rota de servico nao passe por outra cidade da rota antes do ponto de entrada, pois isso mudaria a regra. a solucao usa dijkstra com a restricao de nao expandir a partir das cidades da rota.
Uso de IA   : Para verificacao de erros.
*/

#include <stdio.h>

#define max_n 250
#define inf 1000000000

int w[max_n][max_n];
int dist[max_n];
int visitado[max_n];

int main() {
    int n, m, c, k;

    // le os casos de teste ate a linha de zeros
    while (scanf("%d %d %d %d", &n, &m, &c, &k) == 4) {
        if (n == 0 && m == 0 && c == 0 && k == 0) break;

        // inicializa a matriz de adjacencia com infinito
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                w[i][j] = inf;
            }
            w[i][i] = 0;
        }

        // le as estradas
        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);
            w[u][v] = p;
            w[v][u] = p;
        }

        // calcula o custo de seguir a rota de servico de cada cidade i ate c-1
        int suffix[max_n];
        suffix[c - 1] = 0;
        for (int i = c - 2; i >= 0; i--) {
            suffix[i] = suffix[i + 1] + w[i][i + 1];
        }

        // dijkstra a partir de k
        for (int i = 0; i < n; i++) {
            dist[i] = inf;
            visitado[i] = 0;
        }
        dist[k] = 0;

        for (int passo = 0; passo < n; passo++) {
            // encontra o vertice nao visitado com menor distancia
            int u = -1;
            int menor = inf;
            for (int i = 0; i < n; i++) {
                if (!visitado[i] && dist[i] < menor) {
                    menor = dist[i];
                    u = i;
                }
            }

            if (u == -1) break;
            visitado[u] = 1;

            // se u pertence a rota de servico, nao expande a partir dele pois ao entrar na rota o veiculo deve segui-la ate o fim
            if (u < c) continue;

            // relaxa as arestas a partir de u
            for (int v = 0; v < n; v++) {
                if (w[u][v] != inf && !visitado[v]) {
                    if (dist[v] > dist[u] + w[u][v]) {
                        dist[v] = dist[u] + w[u][v];
                    }
                }
            }
        }

        // resposta: menor custo entre entrar na rota em i e seguir ate c-1
        int resposta = inf;
        for (int i = 0; i < c; i++) {
            if (dist[i] != inf) {
                int custo = dist[i] + suffix[i];
                if (custo < resposta) {
                    resposta = custo;
                }
            }
        }

        printf("%d\n", resposta);
    }

    return 0;
}
