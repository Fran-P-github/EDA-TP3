/**
 * @file model.cpp
 * @brief Implements the Reversi game model.
 * @author Marc S. Ressl
 * @copyright Copyright (c) 2023-2024
 */

#include "raylib.h"

#include "model.h"

#include <iostream>

#define EMPTY_BOARD                             \
    for (int i = 0; i < BOARD_SIZE; i++) {      \
        for (int j = 0; j < BOARD_SIZE; j++) {  \
            model.board[i][j] = PIECE_EMPTY;    \
        }                                       \
    }

 /**
  * @brief Initializes the game model.
  *
  * @param[out] model The GameModel instance to initialize.
  *
  * @details Sets the game to a non-playing initial state and clears timers and board.
  *          After this call, the model represents an empty, not-running game.
  */
void initModel(GameModel& model)
{
    model.gameOver = true;

    model.playerTime[0] = 0;
    model.playerTime[1] = 0;

    EMPTY_BOARD;
}

/**
 * @brief Starts a new game and initializes the board.
 *
 * @param[out] model The GameModel instance to start.
 *
 * @details Sets up the initial Reversi starting position, resets timers,
 *          sets the current player to black and marks the game as running.
 */
void startModel(GameModel& model)
{
    model.gameOver = false;

    model.currentPlayer = PLAYER_BLACK;

    model.playerTime[0] = 0;
    model.playerTime[1] = 0;
    model.turnTimer = GetTime();

    EMPTY_BOARD;
    model.board[BOARD_SIZE / 2 - 1][BOARD_SIZE / 2 - 1] = PIECE_WHITE;
    model.board[BOARD_SIZE / 2 - 1][BOARD_SIZE / 2] = PIECE_BLACK;
    model.board[BOARD_SIZE / 2][BOARD_SIZE / 2] = PIECE_WHITE;
    model.board[BOARD_SIZE / 2][BOARD_SIZE / 2 - 1] = PIECE_BLACK;
}

/**
 * @brief Returns the current player.
 *
 * @param[in] model The GameModel instance.
 * @return The player whose turn it is (PLAYER_BLACK or PLAYER_WHITE).
 */
Player getCurrentPlayer(GameModel& model)
{
    return model.currentPlayer;
}

/**
 * @brief Returns the score for the given player.
 *
 * @param[in] model The GameModel instance.
 * @param[in] player The player for whom to compute the score.
 * @return The number of pieces on the board belonging to the given player.
 */
int getScore(GameModel& model, Player player)
{
    int score = 0;

    for (int y = 0; y < BOARD_SIZE; y++)
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            if (((model.board[y][x] == PIECE_WHITE) &&
                (player == PLAYER_WHITE)) ||
                ((model.board[y][x] == PIECE_BLACK) &&
                    (player == PLAYER_BLACK)))
                score++;
        }

    return score;
}

/**
 * @brief Returns the elapsed timer for the given player (including current turn if active).
 *
 * @param[in] model The GameModel instance.
 * @param[in] player The player whose timer to query.
 * @return The total time (in seconds) that the player has used so far including the current turn.
 */
double getTimer(GameModel& model, Player player)
{
    double turnTime = 0;

    if (!model.gameOver && (player == model.currentPlayer))
        turnTime = GetTime() - model.turnTimer;

    return model.playerTime[player] + turnTime;
}

/**
 * @brief Returns the piece located at a given square.
 *
 * @param[in] model The GameModel instance.
 * @param[in] square The board coordinates to query.
 * @return The Piece value at the requested square (PIECE_EMPTY, PIECE_BLACK, or PIECE_WHITE).
 */
Piece getBoardPiece(GameModel& model, Square square)
{
    return model.board[square.y][square.x];
}

/**
 * @brief Sets the piece at a given square.
 *
 * @param[in,out] model The GameModel instance to modify.
 * @param[in] square The board coordinates to set.
 * @param[in] piece The Piece value to place at the square.
 *
 * @return void
 */
void setBoardPiece(GameModel& model, Square square, Piece piece)
{
    model.board[square.y][square.x] = piece;
}

/**
 * @brief Checks if a square position is valid (inside the board bounds).
 *
 * @param[in] square The square coordinates to validate.
 * @return true if the square is within board bounds, false otherwise.
 */
bool isSquareValid(Square square)
{
    return (square.x >= 0) &&
        (square.x < BOARD_SIZE) &&
        (square.y >= 0) &&
        (square.y < BOARD_SIZE);
}

/**
 * @brief Returns all valid moves for the current player.
 *
 * @param[in] model The GameModel instance.
 * @param[out] validMoves A vector that will be filled with valid move squares.
 *
 * @details Delegates to the overloaded version that can also return direction lists.
 */
void getValidMoves(GameModel& model, Moves& validMoves) {
    getValidMoves(model, validMoves, NULL);
}

/**
 * @brief Returns all valid moves and their direction vectors for the current player.
 *
 * @param[in] model The GameModel instance.
 * @param[out] validMoves A vector that will be filled with valid move squares.
 * @param[out] movesDirectionsptr Optional pointer to a vector that will be filled with direction lists corresponding to each valid move.
 *
 * @return void
 *
 * @details For each empty square, checks all eight directions for a contiguous line of
 *          opponent pieces terminated by an own piece. If such a line is found, the move is valid.
 *          If movesDirectionsptr is provided, the directions that make the move valid are recorded.
 */
void getValidMoves(GameModel& model, Moves& validMoves, std::vector<DirectionsList>* movesDirectionsptr)
{
    Player current = getCurrentPlayer(model);
    Piece oppositePiece = (current == PLAYER_BLACK ? PIECE_WHITE : PIECE_BLACK);
    Piece ownPiece = (current == PLAYER_BLACK ? PIECE_BLACK : PIECE_WHITE);
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            Square move = { x, y };
            if (getBoardPiece(model, move) == PIECE_EMPTY) {
                bool validFound = false;
                int dx, dy;
                DirectionsList directions;
                // Iterate all surrounding squares.
                for (dx = -1; dx <= 1; dx++) {
                    for (dy = -1; dy <= 1; dy++) {
                        // Check there is an adjacent opponent piece.
                        if (!(dx == 0 && dy == 0)
                            && isSquareValid(Square{ x + dx, y + dy })
                            && getBoardPiece(model, Square{ x + dx, y + dy }) == oppositePiece)
                        {
                            bool isContinous = true, ownFound = false;
                            // Walk along the direction to find a terminating own piece.
                            for (int x_shifted = x + 2 * dx, y_shifted = y + 2 * dy;
                                !ownFound && isContinous && isSquareValid(Square({ x_shifted,y_shifted }));
                                x_shifted += dx, y_shifted += dy)
                            {
                                Piece piece = getBoardPiece(model, Square{ x_shifted,y_shifted });
                                if (piece == PIECE_EMPTY) {
                                    isContinous = false;
                                }
                                else if (piece == ownPiece) {
                                    validFound = true;
                                    ownFound = true;
                                    if (movesDirectionsptr != NULL) {
                                        directions.push_back({ dx, dy });
                                    }
                                }
                            }
                        }
                    }
                }
                if (validFound) {
                    validMoves.push_back(move);
                    if (movesDirectionsptr != NULL) {
                        (*movesDirectionsptr).push_back(directions);
                        directions.clear();
                    }
                }
            }
        }
    }
}

/**
 * @brief Plays a move and updates the game state.
 *
 * @param[in,out] model The GameModel instance to modify.
 * @param[in] move The square where the piece will be placed.
 * @param[in] dirs The list of direction vectors that indicate which pieces to flip.
 * @return true if the move was applied (always returns true in current implementation).
 *
 * @details Places the current player's piece on the board, flips opponent pieces along
 *          the provided directions, updates timers, swaps the current player and checks
 *          for game-over condition (no valid moves for both players).
 */
bool playMove(GameModel& model, Square move, DirectionsList dirs)
{
    // Set game piece
    Piece piece =
        (getCurrentPlayer(model) == PLAYER_WHITE)
        ? PIECE_WHITE
        : PIECE_BLACK;

    setBoardPiece(model, move, piece);

    for (auto it = dirs.begin(); it != dirs.end(); it++) {
        for (int x = ((move.x) + (it->dx)), y = ((move.y) + (it->dy));
            getBoardPiece(model, Square{ x,y }) != piece; x += it->dx, y += it->dy) {
            setBoardPiece(model, Square{ x,y }, piece);
        }
    }
    // Update timer
    double currentTime = GetTime();
    model.playerTime[model.currentPlayer] += currentTime - model.turnTimer;
    model.turnTimer = currentTime;

    // Swap player
    model.currentPlayer =
        (model.currentPlayer == PLAYER_WHITE)
        ? PLAYER_BLACK
        : PLAYER_WHITE;

    // Game over?
    Moves validMoves;
    getValidMoves(model, validMoves);

    if (validMoves.size() == 0)
    {
        // Swap player
        model.currentPlayer =
            (model.currentPlayer == PLAYER_WHITE)
            ? PLAYER_BLACK
            : PLAYER_WHITE;

        Moves validMoves;
        getValidMoves(model, validMoves);

        if (validMoves.size() == 0)
            model.gameOver = true;
    }

    return true;
}
