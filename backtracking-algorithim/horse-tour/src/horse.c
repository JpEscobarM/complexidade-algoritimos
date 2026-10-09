//
// Created by jmartins on 09/10/2026.
//

#include "horse.h"

const HorseMovement deltaMoviment[8] =
{
    // ---- PRA CIMA E PRA BAIXO ----
    {-2,  1},
    {-2, -1},
    { 2,  1},
    { 2, -1},

    // ---- DIREITA E ESQUERDA ----
    { 1,  2},
    {-1,  2},
    { 1, -2},
    {-1, -2}
};
