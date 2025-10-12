/**
 * @brief Implements the Reversi game controller
 * @author Marc S. Ressl
 *
 * @copyright Copyright (c) 2023-2024
 */

#include <algorithm>
#include <iostream>

#include "raylib.h"
#include <thread>
#include <chrono>
#include "ai.h"
#include "view.h"
#include "controller.h"

bool printed = false;

bool updateView(GameModel &model)
{
    if (WindowShouldClose())
        return false;

    if (model.gameOver)
    {
        if (IsMouseButtonPressed(0))
        {
            if (isMousePointerOverPlayBlackButton())
            {
                model.humanPlayer = PLAYER_BLACK;

                startModel(model);
            }
            else if (isMousePointerOverPlayWhiteButton())
            {
                model.humanPlayer = PLAYER_WHITE;

                startModel(model);
            }
        }
    }
    else if (model.currentPlayer == model.humanPlayer)
    {
        if (IsMouseButtonPressed(0))
        {
            // Human player
            Square square = getSquareOnMousePointer();

            if (isSquareValid(square))
            {
                Moves validMoves;
                std::vector<DirectionsList> dirsPerMove;
                getValidMoves(model, validMoves, &dirsPerMove);
                
                // Play move if valid
                auto it1 = validMoves.begin();
                auto it2 = dirsPerMove.begin();
                for (; it1 != validMoves.end(); it1++, it2++)
                {
                    if ((square.x == it1->x) &&
                        (square.y == it1->y)) 
                    {
                        #if DEBUG==1
                        std::cout << "Human plays: {" << square.x << ", " << square.y << "}" << std::endl;
                        #endif
                        playMove(model, square, *it2);
                    }
                }
            }
        }
    }
    else
    {
        // AI player
        MoveDirsPair pair = getBestMove(model);
        #if DEBUG==1
        std::cout << "AI moves:    {" << pair.move.x << ", " << pair.move.y << "}" << std::endl;
        #endif
        //std::this_thread::sleep_for(std::chrono::seconds(BOT_DELAY_SECONDS));
        playMove(model, pair.move, pair.dirs);
    }

    if ((IsKeyDown(KEY_LEFT_ALT) ||
         IsKeyDown(KEY_RIGHT_ALT)) &&
        IsKeyPressed(KEY_ENTER))
        ToggleFullscreen();

    drawView(model);

    return true;
}
