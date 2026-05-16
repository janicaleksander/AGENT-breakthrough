//
// Created by Aleksander on 12.04.2026.
//

#ifndef BREAKTHROUGH_GAME_H
#define BREAKTHROUGH_GAME_H
#include "Board.h"
#include <chrono>
#include <functional>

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
    using NewBestCallback = std::function<void(const Move&, int depth)>;

    Game();

    [[nodiscard]] Move rootAlphaBetaPruning(Board& board);
    [[nodiscard]] int alphaBetaPruning(Board& board,int alpha,int beta,int depth, int maxDepth);

    // Iterative deepening with wall-clock budget. Invokes onNewBest every time a deeper
    // search completes and yields a (possibly identical) best move.
    Move iterativeDeepening(Board& board, int timeBudgetMs, const NewBestCallback& onNewBest = {});

    [[nodiscard]] int getNodeVisited() const { return this->nodeVisited; }
    void setCurrentStrategy(STRATEGY_TYPE strategy) { this->currentStrategy = strategy; }
    [[nodiscard]] STRATEGY_TYPE getCurrentStrategy() const { return this->currentStrategy; }

    void setGameDepth(int depth) { this->game_depth = depth; }
    [[nodiscard]] int getGameDepth() const { return this->game_depth; }

    void resetNodeVisited() { this->nodeVisited = 0;}
    [[nodiscard]] bool wasTimeoutSignaled() const { return this->timeoutSignaled; }

private:
    int nodeVisited = 0;
    int game_depth = 5;
    STRATEGY_TYPE currentStrategy = STRATEGY_TYPE::NORMAL;

    std::chrono::steady_clock::time_point deadline{};
    bool timeoutSignaled = false;
    bool useDeadline = false;

    bool checkTimeout();
};


#endif //BREAKTHROUGH_GAME_H
