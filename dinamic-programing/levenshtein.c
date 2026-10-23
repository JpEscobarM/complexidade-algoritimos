#include <stdio.h>
#include <string.h>
#define size 50
#define MIN(a, b, c) ((a < b ? a : b) < c ? (a < b ? a : b) : c)

int recursive_levenshtein(char *x, char *y, int i, int j)
{

    // i = 5
    // j = 3

    if (i == 0)
        return j;
    if (j == 0)
        return i;

    if (x[i - 1] == y[j - 1])
    {
        return recursive_levenshtein(x, y, i - 1, j - 1);
    }
    else
    {
        int lx = recursive_levenshtein(x, y, i - 1, j);
        int ly = recursive_levenshtein(x, y, i, j - 1);
        int l = recursive_levenshtein(x, y, i - 1, j - 1);

        int min = MIN(lx, ly, l);

        return min + 1;
    }

    return 0;
}

int dinamic_levenshtein(char *x, char *y)
{

    int memo[size][size];
    memo[0][0] = 0;

    for (int i = 0; i <= strlen(x); i++)
    {
        for (int j = 0; j <= strlen(y); j++)
        {

            if (i == 0)
            {
                memo[i][j] = j;
            }
            if (j == 0)
            {
                memo[i][j] = i;
            }

            if (x[i - 1] == y[j - 1])
            {
                memo[i][j] = memo[i - 1][j - 1];
            }
            else
            {
                memo[i][j] = MIN(memo[i - 1][j], memo[i][j - 1], memo[i - 1][j - 1]) + 1;
            }
        }
    }

    return memo[strlen(x)][strlen(y)];
}

int main()
{

    char x[size] = "Saturday", y[size] = "Sunday";

    int distancia = recursive_levenshtein(x, y, strlen(x), strlen(y));
    int dsitanciaDinamica = dinamic_levenshtein(x, y);

    printf("\nDISTANCIA ENTRE AS DUAS STRING %d DISTANCIA DINAMICA %d", distancia, dsitanciaDinamica);

    return 0;
}