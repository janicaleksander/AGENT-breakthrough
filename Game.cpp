//
// Created by Aleksander on 12.04.2026.
//

#include "Game.h"

#include <stdexcept>

#include "Utils.h"
#include "heuristics/BalancedHeuristic.h"
#include "heuristics/DefensiveHeuristic.h"
#include "heuristics/OffensiveHeuristic.h"


Game::Game() {
}



Move Game::rootAlphaBetaPruning(Board &board) {
    auto legalMoves = board.getLegalMoves();
    if (legalMoves.empty()) throw std::runtime_error("empty legal moves");
    switch (this->currentHeuristic) {
        case HEURISTIC_TYPE::BALANCED:
            BALANCED_SORT_FUNC(legalMoves, board.isWhiteTurnFunc());
            break;
        default:
            break;
    }
    Move bestMove = legalMoves[0];
    auto isWhiteRoot = board.isWhiteTurnFunc();
    auto SCORE_ALPHA = -INT_MAX;
    auto SCORE_BETA = INT_MAX;
    for (auto &move: legalMoves) {
        board.move(move);
        auto partialScore = alphaBetaPruning(board, SCORE_ALPHA, SCORE_BETA, 1, this->game_depth);
        if (isWhiteRoot) {
            if (partialScore > SCORE_ALPHA) {
                SCORE_ALPHA = partialScore;
                bestMove = move;
            }
        } else {
            if (partialScore < SCORE_BETA) {
                SCORE_BETA = partialScore;
                bestMove = move;
            }
        }
        board.undoMove(move);
    }

    return bestMove;
}


int Game::alphaBetaPruning(Board &board, int alpha, int beta, int depth, int maxDepth) {
    this->nodeVisited += 1;
    if (board.isWhiteWin()) return board.calculateMaxPoints() - depth;
    if (board.isBlackWin()) return -board.calculateMaxPoints() + depth;
    if (depth >= maxDepth || board.isGameEnd()) {
        switch (this->currentHeuristic) {
            case HEURISTIC_TYPE::BALANCED:
                return BalancedHeuristic().evaluate(board);
            case HEURISTIC_TYPE::DEFENSIVE:
                return DefensiveHeuristic().evaluate(board);
            case HEURISTIC_TYPE::OFFENSIVE:
                return OffensiveHeuristic().evaluate(board);
        }
    }

    auto legalMoves = board.getLegalMoves();

    switch (this->currentHeuristic) {
        case HEURISTIC_TYPE::BALANCED:
            BALANCED_SORT_FUNC(legalMoves, board.isWhiteTurnFunc());
            break;
        default:
            break;
    }

    // this is important, cause without proper ordering alpha beta pruning won't be efficient much


    if (board.isWhiteTurnFunc()) {
        auto partialScore = 0;
        for (auto &move: legalMoves) {
            board.move(move);
            partialScore = alphaBetaPruning(board, alpha, beta, depth + 1, maxDepth);
            if (partialScore > alpha) {
                alpha = partialScore;
            }
            board.undoMove(move);
            if (alpha >= beta) {
                return alpha;
            }
        }
        return alpha;
    } else {
        auto partialScore = 0;
        for (auto &move: legalMoves) {
            board.move(move);
            partialScore = alphaBetaPruning(board, alpha, beta, depth + 1, maxDepth);
            if (partialScore < beta) {
                beta = partialScore;
            }
            board.undoMove(move);
            if (alpha >= beta) {
                return beta;
            }
        }
        return beta;
    }
}
