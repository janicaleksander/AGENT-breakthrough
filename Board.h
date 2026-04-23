//
// Created by Aleksander on 06.04.2026.
//

#ifndef BREAKTHROUGH_BOARD_H
#define BREAKTHROUGH_BOARD_H
#include <cstdint>
#include <vector>
#include  <string>


// This is struct for making a move
//move is a simply pair of start idx to end idx
// isCapture is for undo move purpose. 1 if move from -> to was a capture of a pawn
struct Move {
    uint8_t from;
    uint8_t to;
    bool isCapture = false;
    bool operator==(const Move& other) const {
        return this->from == other.from && this->to == other.to && this->isCapture == other.isCapture;
    }

};

class Board {
public:
    Board();
    ~Board();
    void createBoard(const std::vector<std::vector<std::string>>& lines);
    [[nodiscard]]  uint8_t getRows() const {return this->rows_;}
    [[nodiscard]]  uint8_t getCols() const {return this->cols_;}
    [[nodiscard]]  uint64_t getBoard() const;
    [[nodiscard]] uint64_t getWhitePawns() const { return this->pawns_w; }
    [[nodiscard]] uint64_t getBlackPawns() const { return this->pawns_b; }
    [[nodiscard]] bool  isBlack(uint64_t pos) const;
    [[nodiscard]] bool  isWhite(uint64_t pos) const;
    [[nodiscard]] bool  isBlank(uint64_t pos) const;
    [[nodiscard]] bool isGameEnd() ;
    void setTurn(bool isWhite) { this->isWhiteTurn = isWhite; }
    [[nodiscard]] bool isWhiteTurnFunc() const;
    [[nodiscard]] std::vector<Move> getLegalMoves() ;
    void move(Move& move);
    void undoMove(Move& move);

    [[nodiscard]] std::string game_state_to_string() const;


    [[nodiscard]] bool isWhiteWin();
    [[nodiscard]] bool isBlackWin();
    [[nodiscard]] int calculateMaxPoints();

    void overwriteBoard(uint64_t pawns_b, uint64_t pawns_w, bool isWhiteTurn);




private:
    uint8_t rows_;
    uint8_t cols_;
    uint64_t pawns_b;
    uint64_t pawns_w;
    bool isWhiteTurn;

};



#endif //BREAKTHROUGH_BOARD_H
/*GLOBAL TODO*/
/*
 *--pytanie czy mozna na stale przyjac 8x8 zeby budowac pod to heurystyki
  -- cos z tym limitem 64 bitów, bo teraz mam wszystko dla 8x8, ale co jeśli będzie 7x7? wtedy potrzebuje tylko pierwszych 49 bitów od prawej strony (0...48)

    - limit the 64-bit number from left if we don't have board 8x8 (e.g. 7x7 = 49 so we need only first 49 bits from right 0...48)
    -o oznacza pole z którego wykonany został ostatni ruch.
    - maybe generate this const masks dynamically because now i have everything for 8x8
*/