#include <stdio.h>

#define TAM 9
#define AREA 3

typedef struct
{
    int board[TAM][TAM];

} State;

void initBoard(State *currentState)
{
    for (int i = 0; i < TAM; i++)
    {
        for (int j = 0; j < TAM; j++)
        {
            currentState->board[i][j] = 0;
        }
    }

    currentState->board[0][0] = 5;
    currentState->board[0][1] = 3;
    currentState->board[0][4] = 7;

    currentState->board[1][0] = 6;
    currentState->board[1][3] = 1;
    currentState->board[1][4] = 9;
    currentState->board[1][5] = 5;

    currentState->board[2][1] = 9;
    currentState->board[2][2] = 8;
    currentState->board[2][7] = 6;

    currentState->board[3][0] = 8;
    currentState->board[3][4] = 6;
    currentState->board[3][8] = 3;

    currentState->board[4][0] = 4;
    currentState->board[4][3] = 8;
    currentState->board[4][5] = 3;
    currentState->board[4][8] = 1;

    currentState->board[5][0] = 7;
    currentState->board[5][4] = 2;
    currentState->board[5][8] = 6;

    currentState->board[6][1] = 6;
    currentState->board[6][6] = 2;
    currentState->board[6][7] = 8;

    currentState->board[7][3] = 4;
    currentState->board[7][4] = 1;
    currentState->board[7][5] = 9;
    currentState->board[7][8] = 5;

    currentState->board[8][4] = 8;
    currentState->board[8][7] = 7;
    currentState->board[8][8] = 9;
}

// Recebe um valor entre 1 e 9 e verifica se ele pode
// ser colocado na posição indicada por line e column.
//
// Retorno:
// 0 -> valor inválido
// 1 -> valor válido
int validation(State *currentState, int line, int column, int value)
{
    // verifica linha e coluna
    for (int i = 0; i < TAM; i++)
    {
        if (currentState->board[line][i] == value ||
            currentState->board[i][column] == value)
        {
            return 0;
        }
    }

    // identifica o bloco 3x3
    int startLine = (line / AREA) * AREA;
    int startColumn = (column / AREA) * AREA;

    // verifica o bloco 3x3
    for (int i = startLine; i < startLine + AREA; i++)
    {
        for (int j = startColumn; j < startColumn + AREA; j++)
        {
            if (currentState->board[i][j] == value)
            {
                return 0;
            }
        }
    }

    return 1;
}

void printState(State *currentState)
{
    printf("\n");

    for (int i = 0; i < TAM; i++)
    {
        if (i % 3 == 0)
        {
            printf("+-------+-------+-------+\n");
        }

        for (int j = 0; j < TAM; j++)
        {
            if (j % 3 == 0)
            {
                printf("| ");
            }

            printf("%d ", currentState->board[i][j]);
        }

        printf("|\n");
    }

    printf("+-------+-------+-------+\n");
}

int backtracking_sudoku(State *currentState)
{
    // procura a primeira posição vazia
    for (int line = 0; line < TAM; line++)
    {
        for (int column = 0; column < TAM; column++)
        {
            if (currentState->board[line][column] == 0)
            {
                // tenta todos os valores possíveis
                for (int value = 1; value <= TAM; value++)
                {
                    if (validation(currentState, line, column, value))
                    {
                        // FAZ A ESCOLHA
                        currentState->board[line][column] = value;

                        // EXPLORA O NOVO ESTADO
                        if (backtracking_sudoku(currentState))
                        {
                            return 1;
                        }

                        // DESFAZ A ESCOLHA
                        currentState->board[line][column] = 0;
                    }
                }

                // nenhuma escolha funcionou nessa posição
                return 0;
            }
        }
    }

    // se chegou aqui, não existem posições vazias
    return 1;
}

int main()
{
    State currentState;

    initBoard(&currentState);

    printf("Sudoku inicial:\n");
    printState(&currentState);

    if (backtracking_sudoku(&currentState))
    {
        printf("\nSudoku resolvido!\n");
        printState(&currentState);
    }
    else
    {
        printf("\nSudoku sem solucao!\n");
    }

    return 0;
}