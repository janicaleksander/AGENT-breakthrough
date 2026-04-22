//
// Created by Aleksander on 14.04.2026.
//


#include "BalancedHeuristic.h"

#include "../Utils.h"

BalancedHeuristic::BalancedHeuristic() {

}

int BalancedHeuristic::evaluate(Board& board) const {
    auto left_boundary = 0xFEFEFEFEFEFEFEFEULL;
    auto right_boundary = 0x7F7F7F7F7F7F7F7FULL;
    int res = 0;

    /* 1. Piece count */
    res += PAWN_BASE * (__builtin_popcountll(board.getWhitePawns()) - __builtin_popcountll(board.getBlackPawns()));

    /* 2. Calculate the value from position table */
    auto white_partial = 0;
    auto copy_w = board.getWhitePawns();
    while (copy_w > 0) {
        uint8_t pos = __builtin_ctzll(copy_w);
        white_partial += POSITION_WEIGHTS[pos ^ 56];
        copy_w &= (copy_w-1);
    }
    auto black_partial = 0;
    auto copy_b = board.getBlackPawns();
    while (copy_b > 0) {
        uint8_t pos = __builtin_ctzll(copy_b);
        black_partial += POSITION_WEIGHTS[pos];
        copy_b &= (copy_b - 1);
    }
    res += TABLE_VALUE*(white_partial - black_partial);

    /* 3. Reward the safe pieces */
    auto white_attack = (board.getWhitePawns() & left_boundary) << (board.getCols()-1) | (board.getWhitePawns() & right_boundary) << (board.getCols()+1);
    auto black_attack = (board.getBlackPawns() & left_boundary) >>  (board.getCols()+1) |  (board.getBlackPawns() & right_boundary) >> (board.getCols()-1);

    auto white_safe = board.getWhitePawns() & ~black_attack;
    auto black_safe = board.getBlackPawns() & ~white_attack;
    white_partial = 0;
    black_partial = 0;

    while (white_safe > 0) {
        uint8_t pos = __builtin_ctzll(white_safe);
        white_partial += POSITION_WEIGHTS[pos ^ 56] / 2;
        white_safe &= (white_safe-1);
    }
    while (black_safe > 0) {
        uint8_t pos = __builtin_ctzll(black_safe);
        black_partial += POSITION_WEIGHTS[pos] / 2;
        black_safe &= (black_safe-1);
    }

    res += SAFE_PIECES*(white_partial - black_partial);


    return res;
}
