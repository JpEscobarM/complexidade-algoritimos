#include <stdio.h>
#include <limits.h>

#define INF INT_MAX
#define MAX 100

int memo[MAX];

void initMemo()
{
    memo[0] = 0;
    memo[1] = 1;

    for (int i = 2; i < MAX; i++)
    {
        memo[i] = INF;
    }
}

int fib(int n)
{

    if (memo[n] != INF)
        return memo[n]; // se ja tiver o resultado salvo na memoria, retorna ele.

    if (memo[n - 1] != INF && memo[n - 2] != INF) // se ja tiver calculado n-1 e n-2
    {
        memo[n] = memo[n - 1] + memo[n - 2]; // adiciona na memoria

        return memo[n]; // retorna o resultado
    }

    memo[n] = fib(n - 1) + fib(n - 2);

    return memo[n];
}

int main()
{
    initMemo();
    fib(50);

    for (int i = 0; i < MAX; i++)
        if (memo[i] != INF)
            printf("%d ", memo[i]);

    return 0;
}