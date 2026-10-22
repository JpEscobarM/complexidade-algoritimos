#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAIOR_STRING(a, b) ((strlen(a) >= strlen(b) ? a : b))

// Dadas duas sequencia de itens, encontrar a maior
// subsequencia presente em ambos.Uma subsequencia e
// uma sequencia que aparece na mesma ordem relativa, mas
// nao necessariamente contıguos.Por exemplo, na sequencia:
// ”abcdefg”,
// ”abc”, ”abg”, ”bdf”, ”aeg”
// sao subsequencias. - Slide 470.

// Pode-se resolver o problema em termos de subproblemas
// menores.
// Dadas duas sequencias X e Y , de comprimento n e m,
// respectivamente.
// Se a ultima letra dos dois strings e igual, essa letra faz parte
// da maior sequencia comum (lcs). Por ex:
// lcs(”Maria”,”Joana”) e lcs(”Mari”,”Joan”)+’a’.
// Se a ultima letra dos dois strings e diferente, a ultima letra de
// pelo menos um dos strings nao faz parte da solucao.
// lcs(”Mario”,”Joana”)=max(lcs(”Mario”,”Joan”),lcs(”Mari”,”Joana”))

char *lcs(char *str1, char *str2, int tamStr1, int tamStr2)
{

    if (tamStr1 == 0 || tamStr2 == 0)
    {

        char *vazio = malloc(sizeof(char));

        vazio[0] = '\0';

        return vazio;
    }

    if (str1[tamStr1 - 1] == str2[tamStr2 - 1])
    {

        char *anterior = lcs(str1, str2, tamStr1 - 1, tamStr2 - 1);
        int tamAnterior = strlen(anterior);

        char *novaString = malloc(sizeof(char) * tamAnterior + 2);

        strcpy(novaString, anterior);

        novaString[tamAnterior] = str1[tamStr1 - 1];
        novaString[tamAnterior + 1] = '\0';

        free(anterior);

        return novaString;
    }

    char *opcao1 = lcs(str1, str2, tamStr1 - 1, tamStr2);
    char *opcao2 = lcs(str1, str2, tamStr1, tamStr2 - 1);

    if (strlen(opcao1) >= strlen(opcao2))
    {
        free(opcao2);
        return opcao1;
    }

    free(opcao1);
    return opcao2;
}

int size_lcs(char *string1, char *string2, int tam1, int tam2)
{

    if (tam1 == 0 || tam2 == 0)
    {
        return 0;
    }

    if (string1[tam1 - 1] == string2[tam2 - 1])
    {

        int tamanho = size_lcs(string1, string2, tam1 - 1, tam2 - 1);

        return tamanho + 1;
    }

    int t1 = size_lcs(string1, string2, tam1 - 1, tam2);
    int t2 = size_lcs(string1, string2, tam1, tam2 - 1);

    return t1 >= t2 ? t1 : t2;
}

int main()
{

    char texto1[1024], texto2[1024];

    printf("\nDigite o texto 1: ");

    fgets(texto1, sizeof(texto1), stdin);

    printf("\nDigite o texto 2:");
    fgets(texto2, sizeof(texto2), stdin);

    char *textoFInal = lcs(texto1, texto2, strlen(texto1), strlen(texto2));
    int tamanho = size_lcs(texto1, texto2, strlen(texto1), strlen(texto2));
    printf("\n%s size_lcs: %d\n", textoFInal, tamanho);

    return 0;
}