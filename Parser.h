//
// Created by Aleksander on 06.04.2026.
//

#ifndef BREAKTHROUGH_PARSER_H
#define BREAKTHROUGH_PARSER_H
#include <vector>
#include <string>


class Parser {
public:
    Parser();
    ~Parser();
    std::vector<std::vector<std::string>> parseFile(const std::string& fileName);
private:
    [[nodiscard]] static bool isInputCorrect(const std::vector<std::vector<std::string>>& lines);

};



#endif //BREAKTHROUGH_PARSER_H
