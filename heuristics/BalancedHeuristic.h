//
// Created by Aleksander on 14.04.2026.
//

#ifndef BREAKTHROUGH_BALANCEDHEURISTIC_H
#define BREAKTHROUGH_BALANCEDHEURISTIC_H
#include "../Heuristic.h"
#include  "../Board.h"
class BalancedHeuristic : Heuristic {
public:
    BalancedHeuristic();
    [[nodiscard]] int evaluate(Board& board) const override;
private:
};


#endif //BREAKTHROUGH_BALANCEDHEURISTIC_H
