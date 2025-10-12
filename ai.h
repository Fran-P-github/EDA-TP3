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

class Node {
	private:
		GameModel model;
		int value = 0;
		unsigned number = 0;
		unsigned depth = 0;
		std::vector<Node*> children;

	public:
		// Constructor
		Node(GameModel& m) {
			model = m;
			value = 0;
			children.clear();
		}
		~Node() {
			for (auto child : children) {
				//delete child;
				cout << "Borrando child..." << endl;
			}
			children.clear();
		}
		GameModel getModel() { return model; }
		int getValue() { return value; }
		void setValue(int v) { value = v; }
		unsigned getNumber() { return number; }
		void setNumber(unsigned n) { number = n; }
		unsigned getDepth() { return depth; }
		void setDepth(unsigned d) { depth = d; }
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
