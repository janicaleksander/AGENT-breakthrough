//
// Created by Aleksander on 22.04.2026.
//

#ifndef AGENT_BREAKTHROUGH_NORMASTRATEGY_H
#define AGENT_BREAKTHROUGH_NORMASTRATEGY_H
#include "../Strategy.h"
#include  "../Board.h"


class NormalStrategy : public Strategy {
public:
    NormalStrategy();
    [[nodiscard]] virtual int evaluate(Board& board) const;

};



#endif //AGENT_BREAKTHROUGH_NORMASTRATEGY_H
