#include <stdio.h>
#include <string.h>

void valorNegociado(int digito, char *valor)
{
    char resultado[101];
    char digitoChar = digito + '0';
    int tamanho = 0;

    for (int i = 0; valor[i] != '\0'; i++)
    {
        if (valor[i] == digitoChar)
            continue;

        /* Ignora zeros enquanto o resultado ainda está vazio. */
        if (tamanho == 0 && valor[i] == '0')
            continue;

        resultado[tamanho] = valor[i];
        tamanho++;
    }

    resultado[tamanho] = '\0';

    if (tamanho == 0)
        printf("0\n");
    else
        printf("%s\n", resultado);
}

int main(void)
{
    int digito;
    char valor[101];

    while (scanf("%d %100s", &digito, valor) == 2)
    {
        if (digito == 0 && strcmp(valor, "0") == 0)
            break;

        valorNegociado(digito, valor);
    }

    return 0;
}