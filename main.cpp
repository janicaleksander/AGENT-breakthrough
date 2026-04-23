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
