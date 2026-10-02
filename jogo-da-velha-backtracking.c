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

void explorar_backtracking(Estado *estadoAtual)
{   

    if (venceu(estadoAtual))
        return;

    if (tabuleiroCheio(estadoAtual))
        return;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (estadoAtual->tabuleiro[i][j] == ' ')
            {
                // faz a jogada
                estadoAtual->tabuleiro[i][j] = estadoAtual->jogador;

                // guarda jogador atual
                char jogadorAnterior = estadoAtual->jogador;

                // troca jogador
                estadoAtual->jogador =
                    trocaJogador(estadoAtual->jogador);

                // explora o novo estado
                explorar_backtracking(estadoAtual);

                // desfaz a jogada
                estadoAtual->tabuleiro[i][j] = ' ';

                // desfaz a troca de jogador
                estadoAtual->jogador = jogadorAnterior;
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