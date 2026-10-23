#include <stdio.h>

int S[] = {2, 3, 5, 6};
int M = sizeof(S) / sizeof(S[0]);

int C(int S[], int m, int N)
{
    if (N == 0)
        return 1;

    if (N < 0 || m < 0)
        return 0;

    return C(S, m - 1, N) + C(S, m, N - S[m]);
}

int main(void)
{
    int N = 10;

    printf("%d\n", C(S, M - 1, N));

    return 0;
}