// A programacao dinamica tambem pode ser implementada em
// uma abordagem bottom-up, resolvalueendo inicialmente os
// problemas menores e, a partir deles, ir compondo a solucao
// dos problemas maiores, ate resolvalueer o problema original.

// Essa abordagem tambem e chamada de tabulacao, porque
// normalmente monta-se uma tabela para as solucoes dos
// subproblemas.

// definicao do problema:
// O problema da mochila (em ingles, Knapsack problem) e um
// problema de optimizacao combinatoria.
// O nome da-se devido ao modelo de uma situacao em que e
// necessario preencher uma mochila com objetos de diferentes
// pesos e valores. O objetivo e que se preencha a mochila com
// o maior valor possıvel, nao ultrapassando o peso maximo.

// a variacao a seguir é Knapsack 0-1: O numero de objetos de cada tipo e 0 ou 1.
// ou seja, Você não pode levar metade do notebook nem selecionar o mesmo notebook duas vezes. Portanto, “0–1” representa a quantidade escolhida de cada item

#include <stdio.h>
#define max(A, B) (A) > (B) ? (A) : (B)
#define pesomax 500
#define N 45


int value[N + 1] = {0, 92, 57, 49, 68, 60, 43, 67, 84, 87, 72, 92, 57, 49, 68, 60, 43, 67, 84, 87, 72, 92, 57, 49, 68, 60, 43, 67, 84, 87, 72, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 38, 63, 85, 89, 82};
int weight[N + 1] = {0, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 23, 31, 29, 44, 53, 38, 63, 85, 89, 82, 38, 63, 85, 89, 82};

int memo[N + 1][pesomax + 1];

int main(void)
{
    int i, j;

    /* Considera progressivamente os primeiros 0, 1, ..., N itens. */
    for (i = 0; i <= N; i++)
    {

        /* Testa cada capacidade, de 0 até pesomax. */
        for (j = 0; j <= pesomax; j++)
        {

            if (i == 0 || j == 0)
            {
                /* Sem itens ou sem capacidade, o valor obtido é zero.
                   Neste exemplo, todos os pesos são positivos. */
                memo[i][j] = 0;
            }
            else if (weight[i] > j)
            {
                /* O item i não cabe na capacidade j.
                   Mantém o melhor valor usando apenas os itens anteriores. */
                memo[i][j] = memo[i - 1][j];
            }
            else
            {
                /* Opção 1: não levar o item i. */
                int valorSemItem = memo[i - 1][j]; //mantem o peso anterior

                /* Opção 2: levar o item i e aproveitar a capacidade restante
                   com os itens anteriores. */
                int valorComItem =  value[i] + memo[i - 1][j - weight[i]];

                /* Guarda o maior valor entre as duas opções. */
                memo[i][j] = max(valorSemItem, valorComItem);
            }
        }
    }

    printf("%d\n", memo[N][pesomax]);
    return 0;
}