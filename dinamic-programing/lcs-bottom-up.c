#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define s 254
// uma abordagem interessante para o LCS e mais eficiente é armazenar os resultados
// das comparações de ambas as strings (memoization), pode ser feito tanto top-down
// quanto bottom up

// em bottom-up encontra-se lcs(x-1...xi, y1...yj) para cada i e j a partir de uma subsequencia
// menor, e se armazena os resultados em uma matriz com os indices (i,j) a medida que for
// avançando.

int memo[s][s];

int lcs_bottom_up(char *x, char *y)
{

    int tamx = strlen(x);
    int tamy = strlen(y);

    for (int i = 0; i <= tamx; i++)
    {
        for (int j = 0; j <= tamy; j++)
        {
            if (i == 0 || j == 0)
            {
                memo[i][j] = 0;
            }
            else if (x[i - 1] == y[j - 1])
            {
                memo[i][j] = memo[i - 1][j - 1] + 1;
            }
            else if (memo[i - 1][j] > memo[i][j - 1])
            {
                memo[i][j] = memo[i - 1][j];
            }
            else
            {
                memo[i][j] = memo[i][j - 1];
            }
        }
    }
    return memo[tamx][tamy];
}

int main()
{

    char st1[s] = "Saturday", st2[s] = "Sunday";

    // printf("\nDigite a primeira palavra: ");

    // fgets(st1, sizeof(st1), stdin);

    // st1[strcspn(st1, "\n")] = '\0';

    // printf("\nDigite a segunda: ");

    // fgets(st2, sizeof(st2), stdin);

    // st2[strcspn(st2, "\n")] = '\0';

    printf("\n%s %s\n", st1, st2);

    int r = lcs_bottom_up(st1, st2);

    printf("\nResultado: %d\n", r);

    return 0;
}