// Encontrar a menor seq¨uˆencia que contenha duas
// sequˆencias A e B.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define size 256
#define min(a, b) ((a <= b ? a : b))

int memo[size][size];

int scs_memo(char *x, char *y)
{
    int tamx = strlen(x);
    int tamy = strlen(y);

    printf("\nStrings %s %s\n", x, y);

    for (int i = 0; i <= tamx; i++)
    {
        for (int j = 0; j <= tamy; j++)
        {

            if (i == 0)
            {
                memo[i][j] = j;
            }
            else if (j == 0)
            {
                memo[i][j] = i;
            }
            else if (x[i - 1] == y[j - 1])
            {

                memo[i][j] = 1 + memo[i - 1][j - 1];
            }
            else
            {
                memo[i][j] = 1 + min(
                                     memo[i - 1][j],
                                     memo[i][j - 1]);
            }

            printf("ITERACAO[i=%d j=%d] - memo[i][j] = %d x[i]=%c y[j] =%c\n\n", i, j, memo[i][j], x[i], y[j]);
        }
    }

    return memo[tamx][tamy];
}

void imprimir_scs(const char *x, const char *y)
{
    int i = strlen(x);
    int j = strlen(y);

    int tamanho = memo[i][j];
    char resultado[tamanho + 1];

    int pos = tamanho;
    resultado[pos] = '\0';

    while (i > 0 && j > 0)
    {
        if (x[i - 1] == y[j - 1])
        {
            /* Letra comum: inclui uma vez e anda na diagonal. */
            resultado[--pos] = x[i - 1];
            i--;
            j--;
        }
        else if (memo[i - 1][j] <= memo[i][j - 1])
        {
            /* A melhor opção veio de cima: inclui a letra de x. */
            resultado[--pos] = x[i - 1];
            i--;
        }
        else
        {
            /* A melhor opção veio da esquerda: inclui a letra de y. */
            resultado[--pos] = y[j - 1];
            j--;
        }
    }

    /* Se uma string terminou, copia o restante da outra. */
    while (i > 0)
    {
        resultado[--pos] = x[i - 1];
        i--;
    }

    while (j > 0)
    {
        resultado[--pos] = y[j - 1];
        j--;
    }

    printf("%s\n", resultado);
}

int main()
{

    memo[0][0] = 0;
    char string1[size] = "Saturday", string2[size] = "Sunday";

    printf("\n%d\n", scs_memo(string1, string2));

    imprimir_scs(string1, string2);

    return 0;
}