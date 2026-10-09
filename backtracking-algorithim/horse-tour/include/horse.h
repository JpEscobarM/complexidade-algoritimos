//
// Created by jmartins on 09/10/2026.
//

#ifndef HORSE_H
#define HORSE_H
#define POSSIBLE_MOVIMENTS 8
/**
 * @struct HorseMovement
 * @brief Representa o deslocamento de um movimento válido do cavalo.
 *
 * Cada movimento é descrito por uma variação de linha e coluna
 * em relação à posição atual do cavalo no tabuleiro.
 *
 * Exemplo:
 * @code
 * {-2, 1}
 * @endcode
 *
 * significa:
 * - mover 2 linhas para cima;
 * - mover 1 coluna para a direita.
 */
typedef struct
{
    int line;   /**< Variação da linha. */
    int col;    /**< Variação da coluna. */

} HorseMovement;


/**
 * @brief Lista com todos os movimentos possíveis do cavalo.
 *
 * O cavalo sempre se movimenta em formato de "L", variando:
 *
 * - 2 linhas e 1 coluna; ou
 * - 1 linha e 2 colunas.
 *
 * O vetor contém todas as 8 combinações possíveis de deslocamento.
 */
extern const HorseMovement deltaMoviment[POSSIBLE_MOVIMENTS];



#endif //HORSE_H