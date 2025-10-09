/**
 * @brief Implements the Reversi game AI
 * @author Marc S. Ressl
 *
 * @copyright Copyright (c) 2023-2024
 */

#include <cstdlib>

#include "ai.h"
#include "controller.h"

MoveDirsPair getBestMove(GameModel &model)
{
    // To-do: your code goes here...



    // +++ TEST
    // Returns a random valid move...
    Moves validMoves;
    std::vector<DirectionsList> dirsPerMove;
    getValidMoves(model, validMoves, &dirsPerMove);

    int index = rand() % validMoves.size();
    return MoveDirsPair{validMoves[index], dirsPerMove[index]};
    // --- TEST
}
