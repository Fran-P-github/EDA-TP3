/**
 * @brief Implements the Reversi game AI
 * @author Marc S. Ressl
 *
 * @copyright Copyright (c) 2023-2024
 */

#include <cstdlib>
#include <iostream>
#include "ai.h"

static int evaluateNode(Node* node);
static void GenerateTree(Node* node);

// Funcion muy simple para evaluar un nodo hoja, cambiar en un futuro para mejorar el algoritmo.
static int evaluateNode(Node* node) {
	GameModel model = node->getModel();
    Piece playerPiece;
    model.humanPlayer == PLAYER_BLACK ? playerPiece = PIECE_BLACK : playerPiece = PIECE_WHITE;
    unsigned player = 0, ai = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (model.board[i][j] == PIECE_EMPTY) continue;
			model.board[i][j] == playerPiece ? player++ : ai++;
        }
    }
    return ai - player;
}

// Genera un nuevo nivel para el arbol con respecto al nodo ingresado como argumento.
static void GenerateTree(Node* node) {
	Moves validMoves;
    std::vector<DirectionsList> dirsPerMove;
	GameModel model = node->getModel();
    getValidMoves(model, validMoves, &dirsPerMove);
    for (int i = 0; i < validMoves.size(); i++) {
		GameModel newModel = model;
        newModel.lastMove = MoveDirsPair{ validMoves[i], dirsPerMove[i] };
        playMove(newModel, validMoves[i], dirsPerMove[i]);
        node->addChild(new Node(newModel));
    }
}

// Returns best node, or nullptr if there arent any nodes.
Node* Minimax(Node* root) {
    // Generamos 1 nivel del arbol.
    GenerateTree(root);
    auto childNodes = root->getChildren();
    int result = -100, newResult = 0;
    Node* bestNode = nullptr;
    unsigned i = 0, j = 0;
    for (auto child : childNodes) {
        newResult = evaluateNode(child);
        if (newResult >= result) {
            result = newResult;
            bestNode = child;
            j = i;
        }
        cout << i << " | Resultado actual: " << result << " Nodo: " << child << endl;
        i++;
    }
    cout << "Nodo elegido: " << j << " | Valor nodo: " << bestNode << endl;
    return bestNode;
}

MoveDirsPair getBestMove(GameModel &model)
{
    // Implementacion inicial para arbol de 1 solo nivel CRASHEA SI JUGAS DE BLANCO NO ENTIENDO!!
    Node* bestNode = nullptr;
    bestNode = Minimax(new Node(model));
    if(bestNode != nullptr)
        return bestNode->getModel().lastMove;
}
