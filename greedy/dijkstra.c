// Busca encontrar o menor caminho entre s e t

#include <stdio.h>
#include <stdlib.h>

#include <limits.h>
#define INF INT_MAX
#define QTD_VERTICES 10

int matriz[QTD_VERTICES][QTD_VERTICES] = {
    {0, 4, 2, INF, INF, INF, INF, INF, INF, INF},
    {4, 0, 1, 5, INF, INF, INF, INF, INF, INF},
    {2, 1, 0, 8, 10, INF, INF, INF, INF, INF},
    {INF, 5, 8, 0, 2, 6, INF, INF, INF, INF},
    {INF, INF, 10, 2, 0, 3, 7, INF, INF, INF},
    {INF, INF, INF, 6, 3, 0, 1, 4, INF, INF},
    {INF, INF, INF, INF, 7, 1, 0, 2, 6, INF},
    {INF, INF, INF, INF, INF, 4, 2, 0, 3, 5},
    {INF, INF, INF, INF, INF, INF, 6, 3, 0, 2},
    {INF, INF, INF, INF, INF, INF, INF, 5, 2, 0}};

int dist[QTD_VERTICES];

int visited[QTD_VERTICES];

void dijkstra_menor_caminho(int inicio, int fim)
{

    // vertice inicial tem distancia 0
    dist[inicio] = 0;

    for (int i = 0; i < QTD_VERTICES; i++)
    {

        int noAtual = -1; //"u"
        int menor = INF;

        for (int v = 0; v < QTD_VERTICES; v++)
        {

            if (visited[v] == 0 && dist[v] < menor)
            { // se o vertice aindan ao foi visitado e a distancia é menor que infinito

                noAtual = v; // seleciona um nó ainda nao visitado
                menor = dist[v];
            }
        }

        if (noAtual == -1)
            break; // nao tem como chegar no destino,grafo desconexo

        if (noAtual == fim)
            break;

        visited[noAtual] = 1; // marca como visitado

        for (int j = 0; j < QTD_VERTICES; j++)
        {

            if (matriz[noAtual][j] < INF)
            { // atualiza distancia dos vertices conectados

                int distancia = dist[noAtual] + matriz[noAtual][j]; // A distancia calculada para cada vertice v é a distancia ja  calculada para o vertice u, mais o custo da aresta (u,v).

                if (distancia < dist[j])
                    dist[j] = distancia; // Se a distancia calculada e menor que dist(v), dist(v) e atualizada.
            }
        }
    }
}

int main()
{

    int inicio = 0;
    int fim = 9;

    for (int i = 0; i < QTD_VERTICES; i++)
    {
        dist[i] = INF;
        visited[i] = 0;
    }

    dijkstra_menor_caminho(0, 9);

    if (dist[fim] != INF)
    {
        printf("\nA menor distancia é %d\n", dist[fim]);
    }
    else
    {
        printf("\nnao chegou ao destino\n");
    }

    return 0;
}