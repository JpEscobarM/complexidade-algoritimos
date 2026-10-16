#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define TAM 100

void initVet(int *v)
{

    srand(time(NULL));

    for (int i = 0; i < TAM; i++)
        v[i] = rand() % 10;
}

void printVet(int *v)
{

    for (int i = 0; i < TAM; i++)
    {
        printf("%d ", v[i]);
    }
    printf("\n");
}

int main()
{

    int v[TAM] = {0};

    printVet(v);
    initVet(v);
    printVet(v);
}