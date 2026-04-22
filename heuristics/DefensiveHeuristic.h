//
// Created by Aleksander on 14.04.2026.
//

#ifndef BREAKTHROUGH_DEFENSIVEHEURISTIC_H
#define BREAKTHROUGH_DEFENSIVEHEURISTIC_H
#include "../Heuristic.h"


class DefensiveHeuristic : Heuristic {
public:
    DefensiveHeuristic();
    int evaluate(Board &board) const override;
private:

};



#endif //BREAKTHROUGH_DEFENSIVEHEURISTIC_H
