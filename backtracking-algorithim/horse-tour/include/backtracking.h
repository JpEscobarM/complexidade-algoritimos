//
// Created by jmartins on 09/10/2026.
//

#ifndef BACKTRACKING_H
#define BACKTRACKING_H

#define TABLE_SIZE 8
#include "horse.h"

#define EMPTY -1


typedef struct
{
    int table[TABLE_SIZE][TABLE_SIZE];

    HorseMovement currentMovement; //indica o movimento atual

    int level; //indica o passo atual do cavalo

}State;


int backtracking(State *state);
void initState(State *state, int firstLine, int firstColumn);
void printState(State *state);
int validateHorseMovement(State *state);

#endif //BACKTRACKING_H