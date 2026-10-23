#include <stdio.h>

int main()
{

    int num1, num2, num3;

    int vet[3];

    scanf("%d %d %d", &num1, &num2, &num3);

    vet[0] = num1;
    vet[1] = num2;
    vet[2] = num3;

    int maior = -999;

    for (int i = 0; i < 3; i++)
    {
        if (vet[i] >= maior)
        {
            maior = vet[i];
        }
    }

    printf("%d eh o maior", maior);

    return 0;
}