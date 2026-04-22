//
// Created by Aleksander on 06.04.2026.
//

#include "Parser.h"

#include <stdexcept>
#include <fstream>
#include <sstream>
Parser::Parser(){};
Parser::~Parser() = default;
std::vector<std::vector<std::string>> Parser::parseFile(const std::string& fileName) {
    std::ifstream file("../" + fileName);
    if (!file.is_open()) throw std::runtime_error("file not found");

    std::vector<std::vector<std::string>> lines;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::vector<std::string> row;
        std::string token;

        while (iss >> token) {
            row.push_back(token);
        }

        lines.push_back(row);
    }

    if (!isInputCorrect(lines)) throw std::runtime_error("invalid file input");
    return lines;
}


bool Parser::isInputCorrect(const std::vector<std::vector<std::string>>& lines) {
    auto prevLineLength = -1;
    auto lineLength = 0;
    for (const auto& line:lines) {
        lineLength = line.size();
        if (prevLineLength != -1 && prevLineLength != lineLength) {
            return false;
        }
        prevLineLength = line.size();
        for (const auto& token:line) {
            if (token != "B" && token != "W" && token != "_") {
                return false;
            }
        }
    }
    return true;
}

