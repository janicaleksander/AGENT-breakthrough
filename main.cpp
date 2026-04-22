#include <chrono>
#include <iostream>
#include <random>

#include "Board.h"
#include "Game.h"
#include "Parser.h"
#include "CLI11.hpp"
#include "Utils.h"

void drawBoardInConsole(const Board &board) {
    for (int i = board.getRows() - 1; i >= 0; --i) {
        for (int j = 0; j < board.getCols(); ++j) {
            int idx = i * board.getCols() + j;
            if (board.isBlack(idx)) {
                std::cout << "B ";
            } else if (board.isWhite(idx)) {
                std::cout << "W ";
            } else {
                std::cout << "_ ";
            }
        }
        std::cout << std::endl;
    }
}

int main(int argc, char** argv) {
    CLI::App app{"breakthrough"};
    Parser parser{};
    auto lines = parser.parseFile("board.txt");

    int heuristic_type = -1;
    int player_turn = -1;
    int depth = -1;
    bool use_alpha_beta = true;
    bool isBlackRandom = false;
    app.add_option("--heuristic", heuristic_type, "Heuristic type (0: Defensive, 1: Balanced, 2: Offensive)")->required()->check(CLI::Range(0, 2));
    app.add_option("-p,--player", player_turn, "Player turn (0: Black, 1: White)")->required()->check(CLI::Range(0, 1));
    app.add_option("-d,--depth", depth, "Search depth for the AI")->required()->check(CLI::Range(1,MAX_SEARCH_DEPTH));
    app.add_option("-a,--alpha-beta", use_alpha_beta, "Use alpha-beta pruning (default: true)")->required();

    //!!!!
    //THIS IS ONLY WORKING FOR US A WHITE PLAYER
    app.add_option("-r,--random-black", isBlackRandom, "Make Black player random (default: false)")->required();
    CLI11_PARSE(app, argc, argv);


    int rounds = 0;
    // game setup
    Game game{};
    Board board{};


    //heuristic setup
    if (heuristic_type == 0) {
        game.setCurrentHeuristic(HEURISTIC_TYPE::DEFENSIVE);
    } else if (heuristic_type == 1) {
        game.setCurrentHeuristic(HEURISTIC_TYPE::BALANCED);
    }else if (heuristic_type == 2) {
        game.setCurrentHeuristic(HEURISTIC_TYPE::OFFENSIVE);
    }else {
        throw std::invalid_argument("Invalid heuristic type. Must be 0, 1, or 2.");
    }

    if (isBlackRandom && player_turn == 0) {
        throw std::invalid_argument("Invalid configuration: Black player cannot be random if player turn is set to Black.");
    }


    game.setGameDepth(depth);
    board.createBoard(lines);
    board.setTurn(player_turn == 1); // 1 for White, 0 for Black
    std::random_device rd;
    std::mt19937 gen(rd());
    auto start_game = std::chrono::steady_clock::now();
    while (!board.isGameEnd()) {
        std::cout << "TURN: " << (board.isWhiteTurnFunc() ? "White" : "Black") << std::endl;
        rounds += 1;
        auto start_move = std::chrono::steady_clock::now();
        Move move{};
        if (isBlackRandom && !board.isWhiteTurnFunc()) {
            auto valid_moves = board.getLegalMoves();
            std::uniform_int_distribution<> dis(0, valid_moves.size() - 1);
            move = valid_moves[dis(gen)];
        } else if (use_alpha_beta) {
            move = game.rootAlphaBetaPruning(board);
        } else {
            move = game.rootMiniMax(board);
        }


        board.move(move);
        std::cout << "Total nodes visited: " << game.getNodeVisited() << std::endl;
        if (board.isGameEnd()) {
            std::cout << "-----------------" << std::endl;
            std::cout << "Game over! Winner: " << (board.isWhiteWin() ? "White" : "Black") << std::endl;
            std::cout << "Total game time: " << std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - start_game).count() << " seconds\n";
            std::cout<<  "Total rounds: " << rounds << std::endl;

            drawBoardInConsole(board);
            std::cout << "-----------------" << std::endl;
            break;
        }

        drawBoardInConsole(board);
        std::cout << "-----------------" << std::endl;
        std::chrono::duration<double> diff = std::chrono::steady_clock::now() - start_move;
        std::cout << "Move time: " << diff.count() << " seconds\n";
        std::cout << "-----------------" << std::endl;
        game.resetNodeVisited();

    }
    std::cout << "Total game time: " << std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - start_game).count() << " seconds\n";
    return 0;
}
