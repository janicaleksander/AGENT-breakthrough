//
// Created by Aleksander on 14.04.2026.
//

#include "DefensiveHeuristic.h"

#include "../Utils.h"

DefensiveHeuristic::DefensiveHeuristic() = default;

int DefensiveHeuristic::evaluate(Board& board) const {
    auto left_boundary = 0xFEFEFEFEFEFEFEFEULL;
    auto right_boundary = 0x7F7F7F7F7F7F7F7FULL;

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


    /*
    Phalanx (poziomy mur) — pionki stojące obok siebie (j i j+1 w tym samym rzędzie). Nie można ich obejść z boku. W bitboardzie:
     */

    auto white_phalanx = __builtin_popcountll((board.getWhitePawns() & right_boundary) & (board.getWhitePawns() << 1));
    auto black_phalanx = __builtin_popcountll((board.getBlackPawns() & right_boundary) & (board.getBlackPawns() << 1));


    /*
    home row integrity
    Stwórz maskę odpowiadającą Twojemu pierwszemu rzędowi (np. rząd 1 dla Białych).
    Przyznawaj mały bonus punktowy za każdego pionka, który wciąż tam stoi w późniejszych fazach gry.
    To zniechęci algorytm do bezsensownego "ogołacania" tyłów, dopóki nie zostanie do tego zmuszony.
    */
    auto  white_home = 0x00000000000000FFULL;
    auto black_home = 0xFF00000000000000ULL;

    int white_at_home = __builtin_popcountll(board.getWhitePawns() & white_home);
    int black_at_home = __builtin_popcountll(board.getBlackPawns() & black_home);


    /*
        left right balance
    ak to wycenić: Podziel planszę na dwie pionowe połówki (od kolumny A do D oraz od E do H).
    Policz swoje pionki na lewej połówce i na prawej połówce. Im mniejsza różnica między tymi wartościami,
    tym szczelniejsza jest Twoja ogólna obrona na szerokości całej planszy.
    Jeśli różnica staje się duża (np. masz 8 pionków po lewej, a tylko 2 po prawej)
    , powinieneś nałożyć mocną karę punktową za dziurę w obronie.
    */

    auto left_board_part = 0x0F0F0F0F0F0F0F0FULL;
    auto right_board_part =0xF0F0F0F0F0F0F0F0ULL;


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
