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

#include "raylib.h"
#include "ai.h"
#include "view.h"

#define INFINITY 1e9
#define NODE_LIMIT 1e6

#define TIME_LIMIT_SECONDS 38.0 
#define DRAW_INTERVAL 0.1  

static void evaluateNode(Node* node);
static void GenerateTree(Node* node, queue<Node*> &q, GameModel& originalModel);
static Node* Minimax(Node* root, bool isMaxing, GameModel& originalModel, int alpha, int beta);
static bool shouldStop();
static void updateUIIfNeeded(GameModel& model);
static string indent(unsigned level);

static double g_startTime = 0.0;
static double g_lastDrawTime = 0.0;

/**
 * @brief Verifica si se debe detener el cálculo (por tiempo o nodos)
 */
static bool shouldStop() {
    double currentTime = GetTime();
    double elapsed = currentTime - g_startTime;

    if (elapsed >= TIME_LIMIT_SECONDS) {
        return true;
    }

    return false;
}

/**
 * @brief Actualiza la interfaz periódicamente para mantenerla responsiva
 */
static void updateUIIfNeeded(GameModel& model) {
    double currentTime = GetTime();

    // Solo actualizar si pasó suficiente tiempo desde la última actualización
    if (currentTime - g_lastDrawTime >= DRAW_INTERVAL) {
        drawView(model);
        g_lastDrawTime = currentTime;
    }
}

// Funcion muy simple para evaluar un nodo hoja, cambiar en un futuro para mejorar el algoritmo.
static void evaluateNode(Node* node) {
    int result;
	GameModel model = node->getModel();
    Piece playerPiece;
    model.humanPlayer == PLAYER_BLACK ? playerPiece = PIECE_BLACK : playerPiece = PIECE_WHITE;
    unsigned player = 0, ai = 0;
    int pieceValue = 1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (model.board[i][j] == PIECE_EMPTY) continue;
			model.board[i][j] == playerPiece ? player+=pieceValue : ai+=pieceValue;
        }
    }
    result = ai - player;
    node->setValue(result);
}

// Genera un nuevo nivel para el arbol con respecto al nodo ingresado como argumento.
static void GenerateTree(Node* root, queue<Node*> &q, GameModel& originalModel) {
    if (root == nullptr) return;
    q.push(root);
    unsigned numberOfNodes = 1;
    
    while (numberOfNodes < NODE_LIMIT && !q.empty() && !shouldStop()) {
        Node* node = q.front();
        q.pop();
        Moves validMoves;
        std::vector<DirectionsList> dirsPerMove;
        GameModel model = node->getModel();
        getValidMoves(model, validMoves, &dirsPerMove);
        #if DEBUG==1
        cout << "Parent node: " << node->getNumber() << " | Number of Nodes: " << numberOfNodes << endl;
        #endif
        for (int i = 0; i < validMoves.size() && numberOfNodes < NODE_LIMIT; i++) {
            GameModel newModel = model;
            newModel.lastMove = MoveDirsPair{ validMoves[i], dirsPerMove[i] };
            playMove(newModel, validMoves[i], dirsPerMove[i]);
            Node* child = new Node(newModel);
            child->setNumber(numberOfNodes);
            node->addChild(child);
            q.push(child);
            numberOfNodes++;
            #if DEBUG==1
            cout << "+ Child: " << i << " | Node: " << child->getNumber() << endl;
            #endif

            updateUIIfNeeded(originalModel);
        }
    }
}

static string indent(unsigned level) {
    return string(level * 2, ' ');
}

static Node* Minimax(Node* root, bool isMaxing, GameModel& originalModel, int alpha = -INFINITY, int beta = INFINITY) {
    #if DEBUG==1
    std::cout << (isMaxing ? "Maxing" : "Minimizing")
        << " (level=" << level << ") | Node: "
        << root->getNumber()
        << " | Children: " << root->getChildren().size()
        << std::endl;
        unsigned i = 0;
    #endif
    auto childNodes = root->getChildren();
    if (childNodes.empty()) {
        evaluateNode(root);
        return root;
    }

    Node* bestNode = nullptr;

    int bestValue = isMaxing ? -INFINITY : INFINITY;

    for (auto it = childNodes.begin(); it != childNodes.end(); it++) {
        Node* evaluated = Minimax(*it, !isMaxing, originalModel, alpha, beta);
        int newValue = evaluated->getValue();
        #if DEBUG==1
        std::cout << "Child " << i << " -> value: " << newValue
            << " | Node: " << child->getNumber()
            << " | Best so far: " << bestValue
            << std::endl;        
            ++i;
        #endif
        if ((isMaxing && newValue >= bestValue) || (!isMaxing && newValue <= bestValue)) {
            bestValue = newValue;
            bestNode = *it;
        }
        isMaxing ? alpha = max(alpha, newValue) : beta = min(beta, newValue);
        if (beta <= alpha) break;

        updateUIIfNeeded(originalModel);
    }

    root->setValue(bestValue);

    #if DEBUG==1
    std::cout << indent(level)
        << "Best node at level " << level
        << " = " << (bestNode ? to_string(bestNode->getNumber()) : "none")
        << " | Value = " << bestValue
        << std::endl;
    #endif
    return bestNode;
}

MoveDirsPair getBestMove(GameModel &model)
{
    g_startTime = GetTime();
    g_lastDrawTime = g_startTime;
    Node* bestNode = nullptr;
    unsigned numberOfNodes = 0;
    Node* root = new Node(model);
    queue<Node*> q;
    GenerateTree(root, q, model);
    bestNode = Minimax(root, true, model);
    MoveDirsPair pair = bestNode->getModel().lastMove;
    delete root;
    return pair;
}
