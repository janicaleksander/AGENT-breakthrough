    //
// Created by Aleksander on 14.04.2026.
//

#ifndef BREAKTHROUGH_OFFENSIVEHEURISTIC_H
#define BREAKTHROUGH_OFFENSIVEHEURISTIC_H
#include "../Heuristic.h"


    class OffensiveHeuristic : Heuristic{
public:
    OffensiveHeuristic();
    [[nodiscard]] int evaluate(Board &board) const override;
private:

};



#endif //BREAKTHROUGH_OFFENSIVEHEURISTIC_H
