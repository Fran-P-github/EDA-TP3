/**
 * @brief Implements the Reversi game model
 * @author Marc S. Ressl
 *
 * @copyright Copyright (c) 2023-2024
 */

#include "raylib.h"

#include "model.h"

void initModel(GameModel &model)
{
    model.gameOver = true;

    model.playerTime[0] = 0;
    model.playerTime[1] = 0;

    memset(model.board, PIECE_EMPTY, sizeof(model.board));
}

void startModel(GameModel& model)
{
    model.gameOver = false;

    model.currentPlayer = PLAYER_BLACK;

    model.playerTime[0] = 0;
    model.playerTime[1] = 0;
    model.turnTimer = GetTime();

    memset(model.board, PIECE_EMPTY, sizeof(model.board));
    model.board[BOARD_SIZE / 2 - 1][BOARD_SIZE / 2 - 1] = PIECE_WHITE;
    model.board[BOARD_SIZE / 2 - 1][BOARD_SIZE / 2] = PIECE_BLACK;
    model.board[BOARD_SIZE / 2][BOARD_SIZE / 2] = PIECE_WHITE;
    model.board[BOARD_SIZE / 2][BOARD_SIZE / 2 - 1] = PIECE_BLACK;
}

Player getCurrentPlayer(GameModel &model)
{
    return model.currentPlayer;
}

int getScore(GameModel &model, Player player)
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

double getTimer(GameModel &model, Player player)
{
    double turnTime = 0;

    if (!model.gameOver && (player == model.currentPlayer))
        turnTime = GetTime() - model.turnTimer;

    return model.playerTime[player] + turnTime;
}

Piece getBoardPiece(GameModel &model, Square square)
{
    return model.board[square.y][square.x];
}

void setBoardPiece(GameModel &model, Square square, Piece piece)
{
    model.board[square.y][square.x] = piece;
}

bool isSquareValid(Square square)
{
    return (square.x >= 0) &&
           (square.x < BOARD_SIZE) &&
           (square.y >= 0) &&
           (square.y < BOARD_SIZE);
}

/*
    Debe ser valido si se encuentra en el tablero Y si :
    
    casilla vacia seleccionada es adyacente a ficha contraria
    Y
    casilla vacia alineada vertical, horizontal o diagonalmente con casilla propia
*/
void getValidMoves(GameModel &model, Moves &validMoves)
{
    Player current = getCurrentPlayer(model);
    Piece oppositePiece = (current == PLAYER_BLACK ? PIECE_WHITE : PIECE_BLACK);
    Piece ownPiece = (current == PLAYER_BLACK ? PIECE_BLACK : PIECE_WHITE);
    for (int y = 0; y < BOARD_SIZE; y++)
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            Square move = {x, y};
            if(getBoardPiece(model, move) == PIECE_EMPTY)
                validMoves.push_back(move);
        }
    for (auto it = validMoves.begin(); it != validMoves.end(); it++) {
        bool validFound = false;
        int dx, dy;
        for (dx = -1; dx <= 1 && !validFound; dx++) {
            for (dy = -1; dy <= 1 && !validFound; dy++) {
                if (!(dx == 0 && dy == 0) 
                    && isSquareValid(Square{ it->x + dx, it->y + dy }) 
                    && getBoardPiece(model, Square{ it->x + dx, it->y + dy }) == oppositePiece) {
                        for (int x = it->x + 2 * dx, int y = it->y + 2 * dy, bool isContinous = true; 
                            !validFound && isContinous && isSquareValid(Square({ x,y })); x += dx, y += dy) {
                            Piece piece = getBoardPiece(model, Square{ x,y });
                            if (piece == PIECE_EMPTY) {
                                isContinous = false;
                            }
                            else if (piece == ownPiece) {
                                validFound = true;
                            }
                        }
                }
            }
        }
        if (!validFound) {
            validMoves.erase(it);
        }
    }
}   

bool playMove(GameModel &model, Square move)
{
    // Set game piece
    Piece piece =
        (getCurrentPlayer(model) == PLAYER_WHITE)
            ? PIECE_WHITE
            : PIECE_BLACK;

    setBoardPiece(model, move, piece);

    // To-do: your code goes here...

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
