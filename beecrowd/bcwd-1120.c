#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int valorNegociado(int digito, int valor)
{

    int valorNegociado = 0;

    int capacidadeBuffer =2 ;
    char *buffer = malloc(sizeof(char)*capacidadeBuffer);
    buffer[0] = '\0'; // preenche com caracter vazio

    char digitoChar = digito + '0'; // ou valor em decimal do zero digito procurado, em caracteres
    printf("\nDigito original %d - Em char %c\n",digito,digitoChar);



    int count =0;
    while (valor != 0) // enquanto tiver um valor pra dividir
    {
    printf("\n================================");
        printf("\nIteração %d - valor atual %d",count,valor);
        
        int num = valor % 10;   // pega o digito
        printf("\nDigito que saiu: %d",num);
        
         valor = valor / 10; // atualiza o valor
        printf("\nValor atualizado %d", valor);

         if (num == digito) {
              count++;
        printf("\nDigitos no buffer %s", buffer); continue;

         }  

        buffer = realloc(buffer, capacidadeBuffer + 1); // aloca um novo espaco pro digito
        capacidadeBuffer++;

      

        for (int i = strlen(buffer); i > 0; i--) // percorre de tras pra frente colocando os numeros nas posicoes corretas
        {
            buffer[i] = buffer[i - 1];
        }

        buffer[0] = num + '0'; // adiciona na posicao certa o valor em caracter
        printf("\nDigitos no buffer %s", buffer);
        count++;
       
    }


        printf("\nValor negociado=======");
    for(int i =0; i < strlen(buffer); i++)
    {
        
        printf("\nvalor negociado %d",valorNegociado);
        valorNegociado = valorNegociado*10;

        digito = buffer[i]-'0';
        printf("\nDigito %d",digito);
        
        valorNegociado+=digito;
        printf("\nValor com digito adicionado %d", valorNegociado);

    }


    return valorNegociado;
 }

int main()
{

    int digito, valor;

    printf("\nDigite o digito com problema seguido do valor negociado - ");

    scanf("%d %d", &digito, &valor);

    printf("\nDigito com problema: %d\nValor negociado: %d\n", digito, valor);


    valorNegociado(digito,valor);

    return 0;   


}