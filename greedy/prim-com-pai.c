#include <stdio.h>
#include <limits.h>

#define TAM 5
#define INF INT_MAX

int pai[TAM];

int prim(int G[TAM][TAM])
{
    int U[TAM], d[TAM];
    int soma = 0;

    for (int i = 0; i < TAM; i++) {
        U[i] = 0;
        d[i] = INF;
        pai[i] = -1;
    }

    d[0] = 0;

    for (int i = 0; i < TAM; i++) {
        int menor = INF;
        int u = -1;

        for (int j = 0; j < TAM; j++) {
            if (U[j] == 0 && d[j] < menor) {
                menor = d[j];
                u = j;
            }
        }

        if (u == -1) {
            return INF; /* Grafo desconexo. */
        }

        U[u] = 1;
        soma += d[u];

        for (int j = 0; j < TAM; j++) {
            if (U[j] == 0 && G[u][j] < d[j]) {
                d[j] = G[u][j];
                pai[j] = u;
            }
        }
    }

    return soma;
}

int main(void)
{
    /* INF indica ausência de aresta. */
    int G[TAM][TAM] = {
        {  0,   2, INF,   6, INF},
        {  2,   0,   3,   8,   5},
        {INF,   3,   0, INF,   7},
        {  6,   8, INF,   0,   9},
        {INF,   5,   7,   9,   0}
    };

    int custo = prim(G);

    if (custo == INF) {
        printf("O grafo e desconexo.\n");
        return 1;
    }

    printf("Peso total: %d\n", custo);
    printf("Arestas da arvore:\n");

    for (int i = 0; i < TAM; i++) {
        if (pai[i] != -1) {
            printf("%d -- %d (peso %d)\n",
                   pai[i], i, G[pai[i]][i]);
        }
    }

    return 0;
}
