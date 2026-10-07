#include <stdio.h>

#define TROCA_JOGADOR(jogador) ((jogador) == 'X' ? 'O' : 'X')

typedef struct
{
    char tabuleiro[3][3];
    char jogador;

} Estado;

void inicializaEstado(Estado *estadoAtual, char jogadorQueInicia)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            estadoAtual->tabuleiro[i][j] = ' ';
        }
    }

    estadoAtual->jogador = jogadorQueInicia;
}

int venceu(Estado *estadoAtual)
{
    char (*tabuleiro)[3] = estadoAtual->tabuleiro;

    // linhas
    for (int i = 0; i < 3; i++)
    {
        if (tabuleiro[i][0] != ' ' &&
            tabuleiro[i][0] == tabuleiro[i][1] &&
            tabuleiro[i][1] == tabuleiro[i][2])
        {
            return 1;
        }
    }

    // colunas
    for (int j = 0; j < 3; j++)
    {
        if (tabuleiro[0][j] != ' ' &&
            tabuleiro[0][j] == tabuleiro[1][j] &&
            tabuleiro[1][j] == tabuleiro[2][j])
        {
            return 1;
        }
    }

    // diagonal principal
    if (tabuleiro[0][0] != ' ' &&
        tabuleiro[0][0] == tabuleiro[1][1] &&
        tabuleiro[1][1] == tabuleiro[2][2])
    {
        return 1;
    }

    // diagonal secundária
    if (tabuleiro[0][2] != ' ' &&
        tabuleiro[0][2] == tabuleiro[1][1] &&
        tabuleiro[1][1] == tabuleiro[2][0])
    {
        return 1;
    }

    return 0;
}

int tabuleiroCheio(Estado *estadoAtual)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (estadoAtual->tabuleiro[i][j] == ' ')
            {
                return 0;
            }
        }
    }

    return 1;
}

void imprimeTabuleiro(Estado *estadoAtual)
{
    printf("\n");

    for (int i = 0; i < 3; i++)
    {
        printf(" %c | %c | %c\n",
               estadoAtual->tabuleiro[i][0],
               estadoAtual->tabuleiro[i][1],
               estadoAtual->tabuleiro[i][2]);

        if (i < 2)
        {
            printf("---+---+---\n");
        }
    }

    printf("\n");
}

void explorar_backtracking(Estado *estadoAtual)
{
    // caso base: alguém venceu
    if (venceu(estadoAtual))
    {
        printf("Estado vencedor:\n");
        imprimeTabuleiro(estadoAtual);

        return;
    }

    // caso base: empate
    if (tabuleiroCheio(estadoAtual))
    {
        printf("Empate:\n");
        imprimeTabuleiro(estadoAtual);

        return;
    }

    // tenta todas as jogadas possíveis
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (estadoAtual->tabuleiro[i][j] == ' ')
            {
                // faz a jogada
                estadoAtual->tabuleiro[i][j] =
                    estadoAtual->jogador;

                // troca o jogador
                estadoAtual->jogador =
                    TROCA_JOGADOR(estadoAtual->jogador);

                // explora o novo estado
                explorar_backtracking(estadoAtual);

                // desfaz troca do jogador
                estadoAtual->jogador =
                    TROCA_JOGADOR(estadoAtual->jogador);

                // desfaz a jogada
                estadoAtual->tabuleiro[i][j] = ' ';
            }
        }
    }
}

int main()
{
    Estado estadoInicial;

    char jogadorQueComeca = 'X';

    inicializaEstado(&estadoInicial, jogadorQueComeca);

    explorar_backtracking(&estadoInicial);

    return 0;
}