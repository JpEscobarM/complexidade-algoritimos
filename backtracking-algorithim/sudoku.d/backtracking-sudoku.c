#include <stdio.h>

#define TAM 9
#define AREA 3

typedef struct
{
    int board[TAM][TAM];

} State;

int initBoard(State *currentState)
{
    FILE *file = fopen("input.txt", "r");

    if (file == NULL)
    {
        printf("Erro ao abrir input.txt\n");
        return 0;
    }

    for (int i = 0; i < TAM; i++)
    {
        for (int j = 0; j < TAM; j++)
        {
            if (fscanf(file, "%d", &currentState->board[i][j]) != 1)
            {
                printf("Erro ao ler o tabuleiro.\n");
                fclose(file);
                return 0;
            }
        }
    }

    fclose(file);

    return 1;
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