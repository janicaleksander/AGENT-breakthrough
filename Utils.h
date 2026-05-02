//
// Created by Aleksander on 06.04.2026.
//

#ifndef BREAKTHROUGH_UTILS_H
#define BREAKTHROUGH_UTILS_H

#include <algorithm>
#include <functional>
//////////////////////////////////////////////////////////////////////////////////////////////////////
#define FINISH_LINE_WHITE 0xFF00000000000000ULL
#define FINISH_LINE_BLACK 0x00000000000000FFULL

#define LEFT_BOUNDARY 0xFEFEFEFEFEFEFEFEULL
#define RIGHT_BOUNDARY 0x7F7F7F7F7F7F7F7FULL

#define WHITE_HOME 0x00000000000000FFULL
#define BLACK_HOME 0xFF00000000000000ULL


#define LEFT_BOARD_PART 0x0F0F0F0F0F0F0F0FULL
#define RIGHT_BOARD_PART 0xF0F0F0F0F0F0F0F0ULL

#define PAWN_BASE 1000
#define TABLE_VALUE 10
#define SAFE_PIECES 20


#define BEHIND_DEFENCE 400
#define PHALANX 500
#define PAWNS_AT_HOME 250
#define LEFT_RIGHT_BALANCE 350

#define RUNNER 300
#define ATTACK_FROM_COVER 600
#define THREATS 200
#define FORKS 250

#define MAX_SEARCH_DEPTH 10



////////////////////////////////////////////////////////////////////////////////////////////////////
//This is from black perspective (on the bottom is the finish line for black pawns)
const int POSITION_WEIGHTS[64] = {
    24, 24, 24, 24, 24, 24, 24, 24,
    21, 23, 23, 23, 23, 23, 23, 21,
    14, 22, 22, 22, 22, 22, 22, 14,
    9,  15, 21, 21, 21, 21, 15, 9,
    6,  9,  16, 16, 16, 16, 9,  6,
    3,  5,  10, 10, 10, 10, 5,  3,
    2,  3,  3,  3,  3,  3,  3,  2,
    5,  28, 28, 12, 12, 28, 28, 5
};


inline auto BALANCED_SORT_FUNC = [](auto& moves, bool isWhiteTurn) {
    std::sort(moves.begin(), moves.end(),
        [isWhiteTurn](const auto& a, const auto& b) {
            if (a.isCapture != b.isCapture) {
                return a.isCapture > b.isCapture;
            }

            if (isWhiteTurn) {
                return a.to > b.to;
            } else {
                return a.to < b.to;
            }
        }
    );

};
#endif
