//
// Created by jmartins on 09/10/2026.
//

#include "backtracking.h"

#include <stdio.h>
#include <unistd.h>

void initState(State *state, int firstLine, int firstColumn)
{
    for (int i = 0 ; i < TABLE_SIZE;i++)
    {
        for (int j = 0 ; j < TABLE_SIZE; j++)
        {
            state->table[i][j] = EMPTY;
        }
    }

    state->currentMovement.line = firstLine;
    state->currentMovement.col = firstColumn;

    state->level = 0;

    //ja marca a linha inicial como visitada
   // state->table[firstLine][firstColumn] = state->level;


}

void printState(State *state)
{
    printf("\n\t\tTABLE\n");
    for (int i = 0 ; i < TABLE_SIZE; i++)
    {
        printf("|");
        for (int j = 0 ; j < TABLE_SIZE; j++)
        {
            printf("%d|", state->table[i][j]);
        }
        printf("\n");
    }
    printf("\nLevel: %d", state->level);
    printf("\nCurrent Position Line[%d] Column[%d]",state->currentMovement.line,state->currentMovement.col);

}

int validateHorseMovement(State *state)
{
    int line = state->currentMovement.line;
    int col = state->currentMovement.col;


    //testa se esta dentro da tabela , 0 =< linha < TABLE_SIZE &&  0 =< col < TABLE_SIZE
    if ( line < 0 || line >= TABLE_SIZE) return  0;
    if (  col < 0 || col >= TABLE_SIZE) return  0;


    //testar se a posicao atual ja tem um nuemro != 1
    if ( state->table[line][col] != EMPTY ) return  0;


return 1;
}

int backtracking(State *state)
{
    printState(state);

    //valida a posicao atual
    if (!validateHorseMovement(state))
    {
        printf("\nRetornou 0 ");
        return 0;
    }
    printf("\nRetornou 1 ");

    //verifica se está num estado completo (total de movimentos possiveis == tablesize^2 -1
    if ( state->level == (TABLE_SIZE*TABLE_SIZE-1))
    {
        return 1;
    }

    //se a posicao atual for valida e, nao completou o tabuleiro, avança pra uma proxima posicao
    for (int i = 0 ; i < POSSIBLE_MOVIMENTS; i++ )
    {
        //move o cavalo em todas as direcoes possiveis
        int newLine = state->currentMovement.line + deltaMoviment[i].line;
        int newCol =state->currentMovement.col + deltaMoviment[i].col;

        state->table[newLine][newCol] = state->level;
        state->level++;

        //chama recursivo o backtracking no proximo estado
        if (backtracking(state))
        {
            return 1;
        }

        //se a proxima posicao retornar falso, desfaz e testa outra
        state->table[newLine][newCol] = EMPTY;
        state->level--;

    }


    //se nenhuma posicao for possivel, retorna falso
return 0;
}
