/**
 * @brief Implements the Reversi game AI
 * @author Marc S. Ressl
 *
 * @copyright Copyright (c) 2023-2024
 */

#include <cstdlib>
#include <iostream>
#include <queue>
#include <string>
#include <algorithm>

#include "ai.h"

#define INFINITY 1e9
#define NODE_LIMIT 100
#define CHILD_LIMIT 5
#define MAX_DEPTH 10  

static void evaluateNode(Node* node);
static void GenerateTree(Node* node, unsigned* numberOfNodes);

// Funcion muy simple para evaluar un nodo hoja, cambiar en un futuro para mejorar el algoritmo.
static void evaluateNode(Node* node) {
    int result;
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
    result = ai - player;
    node->setValue(result);
}

// Genera un nuevo nivel para el arbol con respecto al nodo ingresado como argumento.
static void GenerateTree(Node* node, unsigned* numberOfNodes) {
	Moves validMoves;
    std::vector<DirectionsList> dirsPerMove;
	GameModel model = node->getModel();
    getValidMoves(model, validMoves, &dirsPerMove);
    int maxChildNodes = min((int)validMoves.size(), CHILD_LIMIT);
    for (int i = 0; i < maxChildNodes; i++) {
        if ((*numberOfNodes) >= NODE_LIMIT) break;
        (*numberOfNodes)++;
		GameModel newModel = model;
        newModel.lastMove = MoveDirsPair{ validMoves[i], dirsPerMove[i] };
        playMove(newModel, validMoves[i], dirsPerMove[i]);
        Node* child = new Node(newModel);
        child->setNumber(*numberOfNodes);
        node->addChild(child);
        cout << "Number of nodes: " << *numberOfNodes << endl;
    }
}


// Returns best node, or nullptr if there arent any nodes.
Node* Minimax(Node* root, bool isMaxing, unsigned* numberOfNodes, unsigned depth) {
        
    cout << (isMaxing ? "Maxing" : "Minimizing")
        << " (depth=" << MAX_DEPTH - depth << ") | Node: " << root->getNumber() << endl;
    
    if (*numberOfNodes >= NODE_LIMIT || depth == 0) {
        evaluateNode(root);
        return root;
    }
    Node* bestNode = nullptr;
    int result, newResult = 0;
    unsigned i = 0, j = 0;
    isMaxing ? (result = -INFINITY) : (result = INFINITY);
    // Expandimos el nodo actual.
    GenerateTree(root, numberOfNodes);
    auto childNodes = root->getChildren();
    for (auto child : childNodes) {

    }
    if (isMaxing) {
        for (auto child : childNodes) {
            Minimax(child, !isMaxing, numberOfNodes, depth-1);
            newResult = child->getValue();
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
    else {
        for (auto child : childNodes) {
            Minimax(child, !isMaxing, numberOfNodes, depth-1);
            newResult = child->getValue();
            if (newResult <= result) {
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
}


MoveDirsPair getBestMove(GameModel &model)
{
    Node* bestNode = nullptr;
    unsigned numberOfNodes = 0;
    bestNode = Minimax(new Node(model), true, &numberOfNodes, MAX_DEPTH);
    return bestNode->getModel().lastMove;
}
