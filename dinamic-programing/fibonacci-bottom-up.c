

// Nesse exemplo, n deve estar entre 0 e MAX_N. Cada posição
// dp[i] guarda a resposta para um subproblema: qual é o valor de Fibonacci de índice i? Cada resultado é calculado uma única vez.
// O tempo é O(n) e a memória usada pelo vetor é O(n).
// Para montar uma solução bottom-up, você precisa definir:

// 1. Estado: o que cada posição da tabela representa.
// 2. Casos base: quais respostas são conhecidas diretamente.
// 3. Transição: como calcular uma resposta usando respostas anteriores.
// 4. Ordem de preenchimento: em que sequência calcular os estados.
// 5. Resposta final: em qual posição está o resultado procurado.
// No Fibonacci, o estado é dp[i], os casos base são dp[0] e dp[1], a transição é a soma dos dois anteriores e a ordem é crescente.

#include <stdio.h>

#define MAX_N 40

int fibonacci(int n)
{
    int dp[MAX_N + 1];

    dp[0] = 0;
    dp[1] = 1;

    for (int i = 2; i <= n; i++)
    {
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    return dp[n];
}

int main(void)
{
    printf("%d\n", fibonacci(5)); /* 5 */
    return 0;
}