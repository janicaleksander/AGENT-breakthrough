#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

#include "Board.h"
#include "Game.h"

namespace {

constexpr int BOARD_SIZE = 8;
constexpr int MOVE_BUDGET_MS = 900;

bool readLine(std::string& line) {
    while (std::getline(std::cin, line)) {
        if (line.find_first_not_of(" \t\r\n") != std::string::npos) {
            return true;
        }
    }
    return false;
}

void writeMove(const Move& m) {
    const int x_from = m.from % BOARD_SIZE;
    const int y_from = m.from / BOARD_SIZE;
    const int x_to   = m.to   % BOARD_SIZE;
    const int y_to   = m.to   / BOARD_SIZE;
    std::cout << x_from << ' ' << y_from << ' ' << x_to << ' ' << y_to << '\n';
    std::cout.flush();
}

Move parseCoordMove(const std::string& line) {
    std::stringstream ss(line);
    int x_from, y_from, x_to, y_to;
    ss >> x_from >> y_from >> x_to >> y_to;
    Move m{};
    m.from = static_cast<uint8_t>(y_from * BOARD_SIZE + x_from);
    m.to   = static_cast<uint8_t>(y_to   * BOARD_SIZE + x_to);
    return m;
}

} // namespace

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    // Format declaration: input coords, output coords.
    std::cout << "1 1\n";
    std::cout.flush();

    std::string line;
    if (!readLine(line)) return 0;

    int cols = 0, rows = 0, playerId = 0;
    {
        std::stringstream ss(line);
        ss >> cols >> rows >> playerId;
    }

    Board board{};
    board.initStartingPosition();

    const bool iAmWhite = (playerId == 0);

    // White always receives the full board on its first turn; discard it.
    if (iAmWhite) {
        if (!readLine(line)) return 0;
    }

    Game game{};

    while (!board.isGameEnd()) {
        const bool myTurn = (board.isWhiteTurnFunc() == iAmWhite);

        if (myTurn) {
            Move chosen = game.iterativeDeepening(
                board,
                MOVE_BUDGET_MS,
                [](const Move& m, int) { writeMove(m); }
            );
            board.move(chosen);
        } else {
            if (!readLine(line)) return 0;
            Move opp = parseCoordMove(line);
            board.move(opp);
        }
    }

    return 0;
}
