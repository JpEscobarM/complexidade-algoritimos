#include <stdio.h>
#include <stdlib.h>

int numeroDaSolucao = 0;
int table[8] = {-1, -1, -1, -1, -1, -1, -1, -1};

int valida(int linha, int coluna)
{
    for (int i = 0; i < coluna; i++)
    {
        // verifica se já existe uma rainha na mesma linha
        if (table[i] == linha)
            return 0;

        // verifica diagonais
        if (table[i] - i == linha - coluna ||
            table[i] + i == linha + coluna)
        {
            return 0;
        }
    }

    return 1;
}

int backtracking(int coluna)
{
    // caso base:
    // conseguiu colocar uma rainha em todas as 8 colunas
    if (coluna == 8)
    {
        numeroDaSolucao++;

        printf("\n%d - |", numeroDaSolucao);

        for (int i = 0; i < 8; i++)
        {
            printf("%d|", table[i] + 1);
        }

        printf("\n");

        return 1;
    }

    // tenta colocar uma rainha em cada linha
    for (int linha = 0; linha < 8; linha++)
    {
        if (valida(linha, coluna))
        {
            // faz a escolha
            table[coluna] = linha;

            // explora próxima coluna
            if (backtracking(coluna + 1) &&
                numeroDaSolucao >= 3)
            {
                return 1;
            }

            // desfaz a escolha
            table[coluna] = -1;
        }
    }

    return 0;
}

int main()
{
    backtracking(0);

    return 0;
}