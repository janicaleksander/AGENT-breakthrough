//
// Created by Aleksander on 14.04.2026.
//

#ifndef BREAKTHROUGH_HEURISTIC_H
#define BREAKTHROUGH_HEURISTIC_H
#include "Board.h"


class Heuristic {
public:
    [[nodiscard]] virtual int evaluate(Board& board) const = 0;
    virtual ~Heuristic() = default;
private:
};



#endif //BREAKTHROUGH_HEURISTIC_H
