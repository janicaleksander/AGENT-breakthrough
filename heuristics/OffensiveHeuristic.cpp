//
// Created by Aleksander on 14.04.2026.
//

#include "OffensiveHeuristic.h"

#include "../Utils.h"

OffensiveHeuristic::OffensiveHeuristic() = default;

int first_bit_from_left(uint64_t x) {
    if (x == 0) return -1;
    return 63 - __builtin_clzll(x);
}

int first_bit_from_right(uint64_t x) {
    if (x == 0) return -1;
    return __builtin_ctzll(x);
}

int OffensiveHeuristic::evaluate(Board &board) const {
    uint64_t W = board.getWhitePawns();
    uint64_t B = board.getBlackPawns();

    int white_pawns = __builtin_popcountll(W);
    int black_pawns = __builtin_popcountll(B);
    int rows = board.getRows();
    int cols = board.getCols();

    /* 1. Biegacz (Runner) - Poprawiona skala */
    int highest_white_row = (first_bit_from_left(W)) / rows;
    int lowest_black_row = (rows - 1) - (first_bit_from_right(B) / rows);

    /* 2. Kolumna Ofensywna (Taran) - */
    int white_attack_from_cover = __builtin_popcountll((W >> cols) & W);
    int black_attack_from_cover = __builtin_popcountll((B >> cols) & B);

    /* 3. Groźby i Widełki (Threats & Forks) */
    auto left_boundary = 0xFEFEFEFEFEFEFEFEULL;
    auto right_boundary = 0x7F7F7F7F7F7F7F7FULL;

    // A. Zliczenie widełek (forks)
    // Które białe pionki fizycznie atakują w danym kierunku zajęte pola
    uint64_t W_attacking_left = (W & left_boundary) & (B >> (cols-1));
    uint64_t W_attacking_right = (W & right_boundary) & (B >> (cols+1));

    uint64_t B_attacking_left = (B & left_boundary) & (W << (cols+1));
    uint64_t B_attacking_right = (B & right_boundary) & (W << (cols-1));

    // Widełki to przecięcie zbioru pionków atakujących w lewo i w prawo
    int white_forks = __builtin_popcountll(W_attacking_left & W_attacking_right);
    int black_forks = __builtin_popcountll(B_attacking_left & B_attacking_right);

    // B. Zliczenie ogólnych gróźb (Threats) - ile wrogich pionków jest na celowniku
    uint64_t white_attacks = ((W & left_boundary) << (cols-1)) | ((W & right_boundary) << (cols+1));
    uint64_t black_attacks = ((B & left_boundary) >> (cols+1)) | ((B & right_boundary) >> (cols-1));

    int white_threats = __builtin_popcountll(white_attacks & B);
    int black_threats = __builtin_popcountll(black_attacks & W);

    return PAWN_BASE * (white_pawns - black_pawns) +
             RUNNER * (highest_white_row - lowest_black_row) +
             ATTACK_FROM_COVER * (white_attack_from_cover - black_attack_from_cover) +
             THREATS * (white_threats - black_threats) +
             FORKS * (white_forks - black_forks);
}

/*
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