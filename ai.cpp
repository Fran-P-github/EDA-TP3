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
#define NODE_LIMIT 35
#define CHILD_LIMIT 5
#define MAX_DEPTH 10  

static void evaluateNode(Node* node);
static void GenerateTree(Node* node, queue<Node*> &q);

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
static void GenerateTree(Node* root, queue<Node*> &q) {
    if (root == nullptr) return;
    q.push(root);
    unsigned numberOfNodes = 1;
    
    while (numberOfNodes < NODE_LIMIT && !q.empty()) {
        Node* node = q.front();
        q.pop();

        Moves validMoves;
        std::vector<DirectionsList> dirsPerMove;
        GameModel model = node->getModel();
        getValidMoves(model, validMoves, &dirsPerMove);

        cout << "Parent node: " << node->getNumber() << " | Number of Nodes: " << numberOfNodes << endl;
        for (int i = 0; i < validMoves.size() && numberOfNodes < NODE_LIMIT; i++) {
            GameModel newModel = model;
            newModel.lastMove = MoveDirsPair{ validMoves[i], dirsPerMove[i] };
            playMove(newModel, validMoves[i], dirsPerMove[i]);
            Node* child = new Node(newModel);
            child->setNumber(numberOfNodes);
            node->addChild(child);
            q.push(child);
            numberOfNodes++;

            cout << "+ Child: " << i << " | Node: " << child->getNumber() << endl;
        }
    }
}

static string indent(unsigned level) {
    return string(level * 2, ' ');
}

Node* Minimax(Node* root, bool isMaxing, unsigned* numberOfNodes, unsigned depth) {
    unsigned level = MAX_DEPTH - depth;
    root->setDepth(level);

    std::cout << indent(level)
        << (isMaxing ? "Maxing" : "Minimizing")
        << " (level=" << level << ", depthRemaining=" << depth << ") | Node: "
        << root->getNumber()
        << " | Children: " << root->getChildren().size()
        << std::endl;

    auto childNodes = root->getChildren();
    if (childNodes.empty()) {
        evaluateNode(root);
        return root;
    }

    Node* bestNode = nullptr;

    int bestValue = isMaxing ? -INFINITY : INFINITY;
    unsigned i = 0;

    for (auto &child : childNodes) {
        Node* evaluated = Minimax(child, !isMaxing, numberOfNodes, depth - 1);
        int newValue = evaluated->getValue();

        std::cout << indent(level + 1)
            << "Child " << i << " -> value: " << newValue
            << " | Node: " << child->getNumber()
            << " | Best so far: " << bestValue
            << std::endl;

        if ((isMaxing && newValue >= bestValue) || (!isMaxing && newValue <= bestValue)) {
            bestValue = newValue;
            bestNode = child;
        }
        ++i;
    }

    root->setValue(bestValue);

    // Aquí usamos la misma 'level' que imprimimos al inicio del nodo
    std::cout << indent(level)
        << "Best node at level " << level
        << " = " << (bestNode ? to_string(bestNode->getNumber()) : "none")
        << " | Value = " << bestValue
        << std::endl;

    return bestNode;
}

MoveDirsPair getBestMove(GameModel &model)
{
    Node* bestNode = nullptr;
    unsigned numberOfNodes = 0;
    Node* root = new Node(model);
    queue<Node*> q;
    GenerateTree(root, q);
    bestNode = Minimax(root, true, &numberOfNodes, MAX_DEPTH);
    delete root;
    return bestNode->getModel().lastMove;
}
