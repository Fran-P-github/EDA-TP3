/**
 * @brief Implements the Reversi game AI
 * @author Marc S. Ressl
 *
 * @copyright Copyright (c) 2023-2024
 */

#ifndef AI_H
#define AI_H

#include "model.h"
#include "controller.h"

#define LEVEL_LIMIT 4
#define NODE_LIMIT 10

class Node {
	private:
		GameModel model;
		int value = 0;
		std::vector<Node*> children;

	public:
		// Constructor
		Node(GameModel& m) {
			model = m;
			value = 0;
			for (auto& child : children) {
				child = nullptr;
			}
		}
		GameModel getModel() { return model; }
		int getValue() { return value; }
		int setValue(int v) { value = v; }
		std::vector<Node*> getChildren() { return children; }
		void addChild(Node* n) { children.push_back(n); }
};

/**
 * @brief Returns the best move for a certain position.
 *
 * @return The best move.
 */
MoveDirsPair getBestMove(GameModel &model);

#endif
