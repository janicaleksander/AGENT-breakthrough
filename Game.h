//
// Created by Aleksander on 12.04.2026.
//

#ifndef BREAKTHROUGH_GAME_H
#define BREAKTHROUGH_GAME_H
#include "Board.h"

enum HEURISTIC_TYPE {
    BALANCED = 0,
    DEFENSIVE = 1,
    OFFENSIVE =2
};

enum STRATEGY_TYPE {
    NORMAL = 0,
};
class Game {
public:
    Game();

    [[nodiscard]] Move rootAlphaBetaPruning(Board& board);
    [[nodiscard]] int alphaBetaPruning(Board& board,int alpha,int beta,int depth, int maxDepth);

    [[nodiscard]] int getNodeVisited() const { return this->nodeVisited; }
    void setCurrentStrategy(STRATEGY_TYPE strategy) { this->currentStrategy = strategy; }
    [[nodiscard]] STRATEGY_TYPE getCurrentStrategy() const { return this->currentStrategy; }

    void setGameDepth(int depth) { this->game_depth = depth; }
    [[nodiscard]] int getGameDepth() const { return this->game_depth; }

    void resetNodeVisited() { this->nodeVisited = 0;}

private:
    int nodeVisited = 0;
    int game_depth = 5;
    STRATEGY_TYPE currentStrategy = STRATEGY_TYPE::NORMAL;
};


#endif //BREAKTHROUGH_GAME_H
