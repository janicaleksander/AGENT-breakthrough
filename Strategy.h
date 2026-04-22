//
// Created by Aleksander on 22.04.2026.
//

#ifndef AGENT_BREAKTHROUGH_STRATEGY_H
#define AGENT_BREAKTHROUGH_STRATEGY_H
#include "Board.h"


class Strategy {
public:
    [[nodiscard]] virtual int evaluate(Board& board) const = 0;
    virtual ~Strategy() = default;
private:


};



#endif //AGENT_BREAKTHROUGH_STRATEGY_H
