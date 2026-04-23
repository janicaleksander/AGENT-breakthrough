#include <chrono>
#include <iostream>
#include <random>

#include "Board.h"
#include "Game.h"
#include "Parser.h"
#include <sstream>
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
    int search_depth = 7;
    int rounds = 0;
    // game setup
    Parser parser{};
    auto lines = parser.parseFile("board.txt");
    Game game{};
    Board board{};
    board.createBoard(lines);
    game.setGameDepth(search_depth);
    std::string line;

    while (std::getline(std::cin,line)) {
        if (line == "END") break;
        std::stringstream ss(line);
        std::string white, black, turn;
        ss >> white >> black >> turn;
        std::cerr<< "Received input: " << line<< " "<< white << " " << black << " " << turn << "\n";
        std::cerr.flush();

        uint64_t pawns_w = std::stoull(white);
        uint64_t pawns_b = std::stoull(black);
        std::cerr<< "Received board state: White pawns: " << pawns_w << ", Black pawns: " << pawns_b << ", Turn: " << turn << std::endl;
        std::cerr.flush();

        bool isWhiteTurn = (turn == "1");
        board.overwriteBoard(pawns_b, pawns_w, isWhiteTurn);
        Move move = game.rootAlphaBetaPruning(board);
        std::cout << (int)move.from << " " << (int)move.to << "\n";
        std::cout.flush();
        std::cout.flush();
    }
    return 0;
}

    /*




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
        auto move = game.rootAlphaBetaPruning(board);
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

     */











/*
     CLI::App app{"breakthrough"};
    Parser parser{};
    auto lines = parser.parseFile("board.txt");

    int player_turn = -1;
    int depth = -1;
    app.add_option("-p,--player", player_turn, "Player turn (0: Black, 1: White)")->required()->check(CLI::Range(0, 1));
    app.add_option("-d,--depth", depth, "Search depth for the AI")->required()->check(CLI::Range(1,MAX_SEARCH_DEPTH));

    CLI11_PARSE(app, argc, argv);


    int rounds = 0;
    // game setup
    Game game{};
    Board board{};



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
        auto move = game.rootAlphaBetaPruning(board);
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


 */