
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DISTANCIA(x1, y1, x2, y2) (sqrt(((x2 - x1) * (x2 - x1)) + ((y2 - y1) * (y2 - y1))))
#define min(a, b) ((a) < (b) ? (a) : (b))

typedef struct
{

    double x;
    double y;

} Ponto;

Ponto *posicoes;
int sizePosicoes, indexPosicoes;

double auxMinDistance(Ponto *pontos, int inicio, int fim, double xMeio, double d)
{
    int quantidade = fim - inicio + 1;
    int meio = inicio + (fim - inicio) / 2;

    /* 1. Intercala as duas metades, que já estão ordenadas por y. */
    Ponto ordenados[quantidade];

    int esquerda = inicio; //onde cada ponto do merge começa
    int direita = meio + 1;//onde cada ponto do merge começa
    int k = 0;

    //dado que, os dois subarrays (Pl e Pr) foram ordenados por p.y em minDistance, faz o merge para manter a ordem no subconjunto Y'
    while (esquerda <= meio && direita <= fim)
    {
        if (pontos[esquerda].y <= pontos[direita].y)
        {
            ordenados[k] = pontos[esquerda];
            esquerda++;
        }
        else
        {
            ordenados[k] = pontos[direita];
            direita++;
        }

        k++;
    }

    //se esquerda faltou terminar entao continua até chegar no maximo (<= meio)
    while (esquerda <= meio)
    {
        ordenados[k++] = pontos[esquerda++];
    }

    //se a direita faltou terminar entao avança o indice da dreita até o fim (<= fiim)
    while (direita <= fim)
    {
        ordenados[k++] = pontos[direita++];
    }

    //coloca os pontos depos do merge no vetor principal P.
    for (int i = 0; i < quantidade; i++)
    {
        pontos[inicio + i] = ordenados[i];
    }

    /* 2. Seleciona a faixa próxima da divisão. Os pontos selecionados continuam ordenados por y. */
    Ponto faixa[quantidade];
    int totalFaixa = 0;

    for (int i = inicio; i <= fim; i++)
    {
        //calcula a distancia de cada ponto p.x em relacao ao meio da subdiviisao, e compara com a distancia
        if (fabs(pontos[i].x - xMeio) < d)
        {
            faixa[totalFaixa] = pontos[i];
            totalFaixa++;
        }
    }

    /* 3. Compara cada ponto com até sete vizinhos seguintes. */
    for (int i = 0; i < totalFaixa; i++)
    {
        int ultimoVizinho = i + 7;

        if (ultimoVizinho >= totalFaixa)
        {
            ultimoVizinho = totalFaixa - 1;
        }

        for (int j = i + 1; j <= ultimoVizinho; j++)
        {
            double distanciaVertical = faixa[j].y - faixa[i].y;

            if (distanciaVertical >= d)
            {
                break;
            }

            double distancia = DISTANCIA(
                faixa[i].x, faixa[i].y,
                faixa[j].x, faixa[j].y);

            if (distancia < d)
            {
                d = distancia;
            }
        }
    }

    return d;
}

double minDistance(Ponto *posicoes, int inicio, int fim)
{
    int quantidade = fim - inicio + 1;

    if (quantidade < 2)
    {
        return INFINITY;
    }

    if (quantidade == 2)
    {
        double d = DISTANCIA(posicoes[inicio].x, posicoes[inicio].y, posicoes[fim].x, posicoes[fim].y);

        /* Devolve esse pequeno trecho ordenado por y. */
        if (posicoes[inicio].y > posicoes[fim].y)
        {
            Ponto aux = posicoes[inicio];
            posicoes[inicio] = posicoes[fim];
            posicoes[fim] = aux;
        }

        return d;
    }

    // calcula o intervalo (fim-inicio) e depois avança metade desse intervalo.
    int meio = inicio + (fim - inicio) / 2;

    /* Salva antes da recursão, pois a ordem dos pontos vai mudar. */
    double xMeio = posicoes[meio].x;

    double metadeEsq = minDistance(posicoes, inicio, meio);
    double metadeDir = minDistance(posicoes, meio + 1, fim);

    double d = min(metadeEsq, metadeDir);

    return auxMinDistance(posicoes, inicio, fim, xMeio, d);
}

int compararPorX(const void *p1, const void *p2)
{
    const Ponto *a = p1;
    const Ponto *b = p2;

    if (a->x < b->x)
        return -1;

    if (a->x > b->x)
        return 1;

    return 0;
}

void printPosicoes(Ponto *posicoes, int tam)
{

    for (int i = 0; i < tam; i++)
    {

        printf("\n%d - (%f,%f)", i, posicoes[i].x, posicoes[i].y);
    }
}

int main()
{

    sizePosicoes = 0;
    indexPosicoes = 0;
    int casosTeste = 0;
   double d;
    

    while (1)
    {

        scanf("%d", &casosTeste);

        if (casosTeste != 0) // ALOCA ESPAÇO PARA AS ITERACOES
        {
            posicoes = realloc(posicoes, sizeof(Ponto) * casosTeste);
            indexPosicoes = 0;
        }

        if (casosTeste == 0) // TERMINOU AS ITERACOES
            break;

        for (int i = 0; i < casosTeste; i++)
        {

            Ponto p;
            scanf("%lf %lf", &p.x, &p.y);

            posicoes[i] = p;
            indexPosicoes++;
        }

       
    
        qsort(posicoes, indexPosicoes, sizeof(Ponto), compararPorX);
        
        d =   minDistance(posicoes,0,indexPosicoes-1);
        
        if(d < 10000){
            printf("%.4lf\n",d);
        }
        else{
            printf("INFINITY\n");
        }

      
    }

    free(posicoes);

    return 0;
}