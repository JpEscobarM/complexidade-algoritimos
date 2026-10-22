#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int valorNegociado(int digito, char *valor)
{

    int valorNegociado = 0;

    int capacidadeBuffer = 2;
    char *buffer = malloc(sizeof(char) * capacidadeBuffer);
    buffer[0] = '\0'; // preenche com caracter vazio

    char digitoChar = digito + '0';

    int count = 0;
    while (strlen(valor) != 0) // enquanto tiver um valor pra dividir
    {

        char num = valor[strlen(valor) - 1]; // pega o ultimo digito

        valor[strlen(valor) - 1] = '\0'; // atualiza o valor

        if (num == digitoChar)
        {
            count++;
            continue;
        }

        buffer = realloc(buffer, capacidadeBuffer + 1); // aloca um novo espaco pro digito
        capacidadeBuffer++;

        for (int i = strlen(buffer); i > 0; i--) // percorre de tras pra frente colocando os numeros nas posicoes corretas
        {
            buffer[i] = buffer[i - 1];
        }

        buffer[0] = num; // adiciona na posicao certa o valor em caracter
        count++;
    }

    for (int i = 0; i < strlen(buffer); i++)
    {

        valorNegociado = valorNegociado * 10;

        printf("\nDigito %d", digito);

        valorNegociado += digito;
    }

    return valorNegociado;
}

int main()
{

    int digito;
    char valor[256];

    printf("\nDigite o digito com problema seguido do valor negociado - ");

    scanf("%d %s", &digito, valor);

    printf("\nValor final %d\n", valorNegociado(digito, valor));

    return 0;
}