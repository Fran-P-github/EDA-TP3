/**
 * @brief Implements the Reversi game AI
 * @author Marc S. Ressl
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
#define NODE_LIMIT 500000
#define TIME_LIMIT_SECONDS 35.0 
#define DRAW_INTERVAL 0.1  

static void evaluateNode(Node* node);
static void GenerateTree(Node* node, queue<Node*>& q, GameModel& originalModel);
static Node* Minimax(Node* root, bool isMaxing, GameModel& originalModel, int alpha, int beta);
static bool shouldStop();
static void updateUIIfNeeded(GameModel& model);
static string indent(unsigned level);

static double g_startTime = 0.0;
static double g_lastDrawTime = 0.0;

/**
 * @brief Checks whether the AI search should stop due to time or node limits.
 *
 * @return true if the time limit has been reached, false otherwise.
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
 * @brief Periodically updates the UI to keep it responsive during long computations.
 *
 * @param model The current game model to render.
 *
 * @note The UI will only update if enough time has passed since the last update.
 */
static void updateUIIfNeeded(GameModel& model) {
    double currentTime = GetTime();

    // Only update if enough time has passed since the last draw
    if (currentTime - g_lastDrawTime >= DRAW_INTERVAL) {
        drawView(model);
        g_lastDrawTime = currentTime;
    }
}

/**
 * @brief Evaluates a leaf node with a basic heuristic.
 *
 * @param node The node to evaluate.
 *
 * @details This simple evaluation compares the number of pieces between the AI and the player.
 *          The function can be improved in the future with more advanced heuristics.
 */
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
            model.board[i][j] == playerPiece ? player += pieceValue : ai += pieceValue;
        }
    }

    result = ai - player;
    node->setValue(result);
}

/**
 * @brief Generates the game tree from the given root node using a breadth-first approach.
 *
 * @param root The root node of the tree.
 * @param q A queue used for breadth-first traversal.
 * @param originalModel The original model used for UI updates.
 *
 * @details This function creates new nodes for all valid moves up to a maximum number of nodes.
 *          The UI is periodically updated to keep the interface responsive.
 */
static void GenerateTree(Node* root, queue<Node*>& q, GameModel& originalModel) {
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

/**
 * @brief Creates an indentation string for debug output.
 *
 * @param level The indentation level.
 * @return A string containing spaces for the given level.
 */
static string indent(unsigned level) {
    return string(level * 2, ' ');
}

/**
 * @brief Applies the Minimax algorithm with alpha-beta pruning.
 *
 * @param root The current node being evaluated.
 * @param isMaxing True if the current player is maximizing, false if minimizing.
 * @param originalModel The original game model (used to refresh the UI).
 * @param alpha The best value that the maximizer can guarantee at this point.
 * @param beta The best value that the minimizer can guarantee at this point.
 *
 * @return A pointer to the best child node based on the evaluation.
 *
 * @note This function recursively explores the game tree to a terminal state or time limit,
 *       applying alpha-beta pruning to reduce the number of nodes evaluated.
 */
static Node* Minimax(Node* root, bool isMaxing, GameModel& originalModel, int alpha = -INFINITY, int beta = INFINITY) {
#if DEBUG==1
    cout << (isMaxing ? "Maxing" : "Minimizing")
        << " | Node: " << root->getNumber()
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
        cout << "Child " << i << " -> value: " << newValue
            << " | Node: " << (*it)->getNumber()
            << " | Best so far: " << bestValue << std::endl;
        ++i;
#endif

        if ((isMaxing && newValue >= bestValue) || (!isMaxing && newValue <= bestValue)) {
            bestValue = newValue;
            bestNode = *it;
        }

        isMaxing ? alpha = max(alpha, newValue) : beta = min(beta, newValue);
        if (beta <= alpha) break; // Alpha-beta pruning

        updateUIIfNeeded(originalModel);
    }

    root->setValue(bestValue);

#if DEBUG==1
    cout << "Best node = "
        << (bestNode ? to_string(bestNode->getNumber()) : "none")
        << " | Value = " << bestValue
        << std::endl;
#endif

    return bestNode;
}

/**
 * @brief Determines the best possible move for the AI player using Minimax with alpha-beta pruning.
 *
 * @param model The current game state.
 * @return The best move and its corresponding directions as a MoveDirsPair.
 *
 * @details This function initializes the game tree, applies Minimax to evaluate the best move,
 *          and returns the move that maximizes the AI's advantage.
 */
MoveDirsPair getBestMove(GameModel& model)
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
