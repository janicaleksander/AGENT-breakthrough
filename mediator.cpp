#include <windows.h>
#include <iostream>
#include <string>
#include <stdexcept>
#include <sstream>

#include "Board.h"
#include "Parser.h"

void drawBoardInConsole(const Board &board) {
    for (int i = board.getRows() - 1; i >= 0; --i) {
        for (int j = 0; j < board.getCols(); ++j) {
            int idx = i * board.getCols() + j;
            if (board.isBlack(idx)) {
                std::cerr << "B ";
            } else if (board.isWhite(idx)) {
                std::cerr << "W ";
            } else {
                std::cerr << "_ ";
            }
        }
        std::cerr << std::endl;
    }
}
HANDLE agent_white_write,agent_white_read;
HANDLE agent_black_write,agent_black_read;

PROCESS_INFORMATION startEngine(const std::string& exePath,
                                 HANDLE& hStdinWrite,
                                 HANDLE& hStdoutRead) {
    HANDLE hStdinRead, hStdoutWrite;

    SECURITY_ATTRIBUTES sa = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };

    // Pipe dla stdin silnika
    if (!CreatePipe(&hStdinRead, &hStdinWrite, &sa, 0))
        throw std::runtime_error("CreatePipe stdin failed");

    // Pipe dla stdout silnika
    if (!CreatePipe(&hStdoutRead, &hStdoutWrite, &sa, 0))
        throw std::runtime_error("CreatePipe stdout failed");

    // Uchwyt do zapisu przez mediatora nie może być dziedziczony
    SetHandleInformation(hStdinWrite, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(hStdoutRead, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput  = hStdinRead;
    si.hStdOutput = hStdoutWrite;
    si.hStdError  = GetStdHandle(STD_ERROR_HANDLE);

    PROCESS_INFORMATION pi = {};
    if (!CreateProcessA(exePath.c_str(), NULL, NULL, NULL,
                        TRUE, 0, NULL, NULL, &si, &pi))
        throw std::runtime_error("CreateProcess failed: " + exePath);

    CloseHandle(hStdinRead);
    CloseHandle(hStdoutWrite);

    return pi;
}

void writeToPipe(HANDLE hPipe, const std::string& data) {
    DWORD written;
    if (!WriteFile(hPipe, data.c_str(), (DWORD)data.size(), &written, NULL))
        throw std::runtime_error("WriteFile failed");
}

std::string _readLineFromPipe(HANDLE hPipe) {
    std::string result;
    char ch;
    DWORD read;
    while (true) {
        if (!ReadFile(hPipe, &ch, 1, &read, NULL) || read == 0)
            throw std::runtime_error("ReadFile failed");
        if (ch == '\n') break;
        result += ch;
    }
    return result;
}

std::tuple<std::string, std::string> readMoveFromAgent(HANDLE hPipe) {
    std::string line = _readLineFromPipe(hPipe);

    std::stringstream ss(line);
    std::string a, b;
    std::cerr <<"LINE LINE " << line << std::endl;
    if (!(ss >> a >> b)) {
        throw std::runtime_error("Invalid input format");
    }

    return {a, b};
}
//TODO write to agent

int main(int argc, char* argv[]) {

    if (argc < 4) {
        std::cerr << "mediator.exe <silnik1.exe> <silnik2.exe>  <0,1>\n";
        return 1;
    }
    Parser parser{};
    auto lines = parser.parseFile("board.txt");
    auto agent_white_process = startEngine(argv[1],agent_white_write,agent_white_read);
    auto agent_black_process = startEngine(argv[2],agent_black_write,agent_black_read);
    if (agent_white_process.hProcess == NULL || agent_black_process.hProcess == NULL) {
        std::cerr << "Failed to start one of the engines.\n";
        return 1;
    }

    // 0 - black
    // 1 -  white
    int whiteTurn = std::stoi(argv[3]);
    Board board{};
    board.createBoard(lines);
    if (whiteTurn == 1) {
        board.setTurn(true);
    } else {
        board.setTurn(false);
    }

    drawBoardInConsole(board);

    while (!board.isGameEnd()) {
        if (board.isWhiteTurnFunc()) {
            writeToPipe(
                agent_white_write,
                board.game_state_to_string()
            );

            auto [from, to] = readMoveFromAgent(agent_white_read);
            std::cerr<< "Received move from white agent: " << from << " -> " << to << std::endl;
            Move move = {(uint8_t)std::stoi(from), (uint8_t)std::stoi(to)};
            board.move(move);
            drawBoardInConsole(board);
            //send to agent white
            //wait
        }else {
            writeToPipe(
                agent_black_write,
                board.game_state_to_string()
            );
            auto [from, to] = readMoveFromAgent(agent_black_read);
            std::cerr<< "Received move from black agent: " << from << " -> " << to << std::endl;
            Move move = {(uint8_t)std::stoi(from), (uint8_t)std::stoi(to)};
            board.move(move);
            drawBoardInConsole(board);
            //send to agent black
            //wait
        }
        // -> agent
        // <- agent

        // -> agent 2
        // <- agent 2
    }
    drawBoardInConsole(board);

}



