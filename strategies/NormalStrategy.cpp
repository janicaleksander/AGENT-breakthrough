//
// Created by Aleksander on 22.04.2026.
//

#include "NormalStrategy.h"
#include "../Board.h"
#include "../heuristics/BalancedHeuristic.h"
#include "../heuristics/DefensiveHeuristic.h"
#include "../heuristics/OffensiveHeuristic.h"

NormalStrategy::NormalStrategy() = default;

int NormalStrategy::evaluate(Board& board) const {
    uint64_t wp = board.getWhitePawns();
    uint64_t bp = board.getBlackPawns();

    if (wp == 0) return -10000;
    if (bp == 0) return 10000;

    int white_material = __builtin_popcountll(wp);
    int black_material = __builtin_popcountll(bp);

    int my_delta = board.isWhiteTurnFunc() ? (white_material - black_material) : (black_material - white_material);

    int rows = board.getRows();
    int most_advanced_white = (63 - __builtin_clzll(wp)) / rows;
    int most_advanced_black = __builtin_ctzll(bp) / rows;

    if (board.isWhiteTurnFunc()) {
        // Biały boi się Czarnego blisko zera
        if (most_advanced_black <= 2) {
            return DefensiveHeuristic().evaluate(board);
        }
    } else {
        // Czarny boi się Białego blisko końca planszy
        if (most_advanced_white >= rows - 3) {
            return DefensiveHeuristic().evaluate(board);
        }
    }

    // Nasz własny pionek blisko mety)
    if (board.isWhiteTurnFunc()) {
        if (most_advanced_white >= rows - 3) {
            return OffensiveHeuristic().evaluate(board);
        }
    } else {
        if (most_advanced_black <= 2) {
            return OffensiveHeuristic().evaluate(board);
        }
    }

    if (my_delta >= 3) {
        return DefensiveHeuristic().evaluate(board); // Wygrywam -> Muruję
    } else if (my_delta <= -3) {
        return OffensiveHeuristic().evaluate(board); // Przegrywam -> Szarżuję
    }

    // Środek gry
    return BalancedHeuristic().evaluate(board);
}