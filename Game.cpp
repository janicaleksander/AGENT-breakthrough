//
// Created by Aleksander on 12.04.2026.
//

#include "Game.h"

#include <climits>
#include <stdexcept>

#include "Utils.h"
#include "heuristics/BalancedHeuristic.h"
#include "heuristics/DefensiveHeuristic.h"
#include "heuristics/OffensiveHeuristic.h"
#include "strategies/NormalStrategy.h"


Game::Game() {
}


bool Game::checkTimeout() {
    if (!this->useDeadline) return false;
    if (this->timeoutSignaled) return true;
    if (std::chrono::steady_clock::now() >= this->deadline) {
        this->timeoutSignaled = true;
        return true;
    }
    return false;
}


Move Game::rootAlphaBetaPruning(Board &board) {
    auto legalMoves = board.getLegalMoves();
    if (legalMoves.empty()) throw std::runtime_error("empty legal moves");

    BALANCED_SORT_FUNC(legalMoves, board.isWhiteTurnFunc());
    Move bestMove = legalMoves[0];

    auto isWhiteRoot = board.isWhiteTurnFunc();
    auto SCORE_ALPHA = -INT_MAX;
    auto SCORE_BETA = INT_MAX;
    for (auto &move: legalMoves) {
        board.move(move);
        auto partialScore = alphaBetaPruning(board, SCORE_ALPHA, SCORE_BETA, 1, this->game_depth);
        board.undoMove(move);
        if (this->timeoutSignaled) return bestMove;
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
    }

    return bestMove;
}


Move Game::iterativeDeepening(Board &board, int timeBudgetMs, const NewBestCallback &onNewBest) {
    this->deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeBudgetMs);
    this->timeoutSignaled = false;
    this->useDeadline = true;

    auto legalMoves = board.getLegalMoves();
    if (legalMoves.empty()) throw std::runtime_error("empty legal moves");
    BALANCED_SORT_FUNC(legalMoves, board.isWhiteTurnFunc());

    Move bestMove = legalMoves[0];
    if (onNewBest) onNewBest(bestMove, 0);

    for (int depth = 1; depth <= MAX_SEARCH_DEPTH; ++depth) {
        this->game_depth = depth;
        Move candidate = rootAlphaBetaPruning(board);
        if (this->timeoutSignaled) break;
        bestMove = candidate;
        if (onNewBest) onNewBest(bestMove, depth);
        if (std::chrono::steady_clock::now() >= this->deadline) break;
    }

    this->useDeadline = false;
    return bestMove;
}


int Game::alphaBetaPruning(Board &board, int alpha, int beta, int depth, int maxDepth) {
    this->nodeVisited += 1;
    if ((this->nodeVisited & 0x3FF) == 0 && checkTimeout()) return 0;
    if (board.isWhiteWin()) return board.calculateMaxPoints() - depth;
    if (board.isBlackWin()) return -board.calculateMaxPoints() + depth;
    if (depth >= maxDepth || board.isGameEnd()) {
        switch (this->currentStrategy) {
            case STRATEGY_TYPE::NORMAL:
                return NormalStrategy().evaluate(board);
            default:
                throw std::runtime_error("Unknown strategy type");
        }
    }

    // this is important, cause without proper ordering alpha beta pruning won't be efficient much
    auto legalMoves = board.getLegalMoves();
    BALANCED_SORT_FUNC(legalMoves, board.isWhiteTurnFunc());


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
