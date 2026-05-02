//
// Created by Aleksander on 14.04.2026.
//

#include "DefensiveHeuristic.h"

#include "../Utils.h"

DefensiveHeuristic::DefensiveHeuristic() = default;

int DefensiveHeuristic::evaluate(Board& board) const {
    auto left_boundary = LEFT_BOUNDARY;
    auto right_boundary = RIGHT_BOUNDARY;

    auto white_pawns = __builtin_popcountll(board.getWhitePawns());
    auto black_pawns = __builtin_popcountll(board.getBlackPawns());

    /*1.
    bonus points for each pawn that have a defense behind

    *
  * _ *
    */

    //whites
    int white_pawns_behind = 0;
    white_pawns_behind += __builtin_popcountll(((board.getWhitePawns() & left_boundary) >> (board.getCols() + 1)) & board.getWhitePawns());
    white_pawns_behind += __builtin_popcountll(((board.getWhitePawns() & right_boundary) >> (board.getCols() - 1)) & board.getWhitePawns());

    //black
    int black_pawns_behind = 0;

    black_pawns_behind += __builtin_popcountll(((board.getBlackPawns() & left_boundary) << (board.getCols() - 1)) & board.getBlackPawns());
    black_pawns_behind += __builtin_popcountll(((board.getBlackPawns() & right_boundary) << (board.getCols() + 1)) & board.getBlackPawns());




    auto white_phalanx = __builtin_popcountll((board.getWhitePawns() & right_boundary) & (board.getWhitePawns() << 1));
    auto black_phalanx = __builtin_popcountll((board.getBlackPawns() & right_boundary) & (board.getBlackPawns() << 1));



    auto white_home = WHITE_HOME;
    auto black_home = BLACK_HOME;

    int white_at_home = __builtin_popcountll(board.getWhitePawns() & white_home);
    int black_at_home = __builtin_popcountll(board.getBlackPawns() & black_home);



    auto left_board_part = LEFT_BOARD_PART;
    auto right_board_part = RIGHT_BOARD_PART;


    int white_left_side = __builtin_popcountll(board.getWhitePawns() & left_board_part); ;
    int white_right_side = __builtin_popcountll(board.getWhitePawns() & right_board_part);

    int black_left_side = __builtin_popcountll(board.getBlackPawns() & left_board_part) ;
    int black_right_side =  __builtin_popcountll(board.getBlackPawns() & right_board_part);





    return
    PAWN_BASE * (white_pawns - black_pawns)
    + PHALANX * (white_phalanx - black_phalanx)
    + BEHIND_DEFENCE * (white_pawns_behind - black_pawns_behind)
    + PAWNS_AT_HOME*(white_at_home - black_at_home)
    - LEFT_RIGHT_BALANCE*(std::abs(white_left_side - white_right_side) - std::abs(black_left_side-black_right_side));
}

/*
 *

56 57 58 59 60 61 62 63
48 49 50 51 52 53 54 55
40 41 42 43 44 45 46 47
32 33 34 35 36 37 38 39
24 25 26 27 28 29 30 31
16 17 18 19 20 21 22 23
8  9  10 11 12 13 14 15
0  1  2  3  4  5  6  7

a  b  c  d  e  f  g  h
*/
