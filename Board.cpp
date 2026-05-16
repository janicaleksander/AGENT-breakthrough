//
// Created by Aleksander on 06.04.2026.
//

#include "Board.h"

#include <bitset>
#include <stdexcept>

#include "Game.h"
#include "Utils.h"
#include "heuristics/BalancedHeuristic.h"
#include <sstream>

Board::Board() : rows_(0), cols_(0), pawns_b(0UL), pawns_w(0UL), isWhiteTurn(true) {

}

Board::~Board() = default;

/*
We have to store whole n x m board in one variable, so we assume
that out max is 8x8 so we have to 64 bits to store each position (0..63)

These is a trick, we dont have to another struct e.g. for indication color of pawn
we create two separate 64bits variables one for B one for W
and then to get whole board we are using BIT OR operation
*/
void Board::createBoard(const std::vector<std::vector<std::string> > &lines) {
    if (lines.empty() || lines[0].empty()) throw std::runtime_error("empty board");

    this->pawns_b = 0;
    this->pawns_w = 0;
    this->rows_ = lines.size();
    this->cols_ = lines[0].size();

    for (int i = 0; i < this->rows_; ++i) {
        for (int j = 0; j < this->cols_; ++j) {
            int bitIndex = (this->rows_ - 1 - i) * this->cols_ + j;

            if (lines[i][j] == "B") {
                this->pawns_b |= (1ULL << bitIndex);
            } else if (lines[i][j] == "W") {
                this->pawns_w |= (1ULL << bitIndex);
            }
        }
    }
}


uint64_t  Board::getBoard() const {
    return this->pawns_b | this->pawns_w;
}

/*
0 -> false
!= 0 -> true
so there can only be true if we have 1 on the same position -> that means there is pawn with B/W color
*/
bool  Board::isBlack(uint64_t pos) const {
    return this->pawns_b & (1ULL << pos);
}

bool  Board::isWhite(uint64_t pos) const {
    return this->pawns_w & (1ULL << pos);
}

bool  Board::isBlank(uint64_t pos) const {
    return (this->getBoard() & (1ULL << pos)) == 0;
}
bool  Board::isWhiteTurnFunc() const {
    return this->isWhiteTurn;
}

/*
Illegal moves:
    - go more than one position
    - go back
    - go forward where is another pawn B or W
    - go diagonal right up/ left up where is my pawn
    - go outside the board
*/

std::vector<Move> Board::getLegalMoves() {
    std::vector<Move> legalMoves;
    legalMoves.reserve(48); // max possible moves in one position is 48 (16 forward + 16 left up + 16 right up)
    auto empty = ~(this->getBoard());
    auto left_boundary = 0xFEFEFEFEFEFEFEFE; //  11111110
    auto right_boundary = 0x7F7F7F7F7F7F7F7F; // 01111111

    if (this->isWhiteTurn) {
        //forward
        auto white_forward = (this->pawns_w << this->cols_) & empty;
        // i made a mistake because i tried only move one bit forward
        // but now every 1ones are going forward


        //left up
        // so we are using a left mask -> left mask have a 0s on first column
        // so first we have to filter thats moves, because there are not allowed
        //also move diagonally on our pawn is not allowed so then we have to filter
        //that move is valid only if doesn't touch out pawn (~this->pawns_x)

        // so on the board are now only allowed moves (ones)
        auto white_left_up = ((this->pawns_w & left_boundary) << (this->cols_ - 1)) & (~this->pawns_w);

        //right up
        auto white_right_up = ((this->pawns_w & right_boundary) << (this->cols_ + 1)) & (~this->pawns_w);

        while (white_forward > 0) {
            uint8_t to = __builtin_ctzll(white_forward);
            uint8_t from = to - this->cols_;
            legalMoves.push_back(Move{.from = from, .to = to});
            white_forward &= (white_forward - 1);
        }

        while (white_left_up > 0) {
            uint8_t to = __builtin_ctzll(white_left_up);
            uint8_t from = to - (this->cols_ - 1);
            legalMoves.push_back(Move{.from = from, .to = to});
            white_left_up &= (white_left_up - 1);
        }
        while (white_right_up > 0) {
            uint8_t to = __builtin_ctzll(white_right_up);
            uint8_t from = to - (this->cols_ + 1);
            legalMoves.push_back(Move{.from = from, .to = to});
            white_right_up &= (white_right_up - 1);
        }
    } else {
        //forward
        auto black_down = (this->pawns_b >> this->cols_) & empty;
        //left down

        auto black_left_down = ((this->pawns_b & left_boundary) >> (this->cols_ + 1)) & (~this->pawns_b);


        //right down
        auto black_right_down = ((this->pawns_b & right_boundary) >> (this->cols_ - 1)) & (~this->pawns_b);


        while (black_down > 0) {
            uint8_t to = __builtin_ctzll(black_down);
            uint8_t from = to + this->cols_;
            legalMoves.push_back(Move{.from = from, .to = to});
            black_down &= (black_down - 1);
        }
        while (black_left_down > 0) {
            uint8_t to = __builtin_ctzll(black_left_down);
            uint8_t from = to + (this->cols_ + 1);
            legalMoves.push_back(Move{.from = from, .to = to});
            black_left_down &= (black_left_down - 1);
        }
        while (black_right_down > 0) {
            uint8_t to = __builtin_ctzll(black_right_down);
            uint8_t from = to + (this->cols_ - 1);
            legalMoves.push_back(Move{.from = from, .to = to});
            black_right_down &= (black_right_down - 1);
        }
    }
    return legalMoves;
}


/* moving:
- move pawn from our variable from one to another position
- mark  'o' on the field form which were a move
- when we hit another player pawn we have to mark in HIS variable
- we have to throw an error if we want to move pawn but there is no our pawn on 'from' position
*/

//we are returning a last move (because we have to mark this on the board as a 'o'
void Board::move(Move &move) {
    move.isCapture = false;
    if (isWhiteTurn) {
        // white turn
        // make 0 in my pawn
        // // make 1 in my pawn
        // //if 'to' is enemy pawn -> change there to 0
        if (!this->isWhite(move.from)) throw std::runtime_error("no white pawn on from position");
        this->pawns_w &= ~(1ULL << move.from);
        this->pawns_w |= (1ULL << move.to);
        if (this->isBlack(move.to)) {
            this->pawns_b &= ~(1ULL << move.to);
            move.isCapture = true;
        }
    } else {
        // black turn
        if (!this->isBlack(move.from)) throw std::runtime_error("no black pawn on from position");
        this->pawns_b &= ~(1ULL << move.from);
        this->pawns_b |= (1ULL << move.to);
        if (this->isWhite(move.to)) {
            move.isCapture = true;
            this->pawns_w &= ~(1ULL << move.to);
        }
    }
    this->isWhiteTurn = !this->isWhiteTurn;
}

void Board::undoMove(Move &move) {
    this->isWhiteTurn = !this->isWhiteTurn;
    if (this->isWhiteTurn) {
        if (!this->isWhite(move.to)) throw std::runtime_error("no white pawn on to position");
        this->pawns_w &= ~(1ULL << move.to);
        this->pawns_w |= (1ULL << move.from);
        if (move.isCapture) {
            this->pawns_b |= (1ULL << move.to);
        }
    } else {
        if (!this->isBlack(move.to)) throw std::runtime_error("no white pawn on to position");
        this->pawns_b &= ~(1ULL << move.to);
        this->pawns_b |= (1ULL << move.from);
        if (move.isCapture) {
            this->pawns_w |= (1ULL << move.to);
        }
    }
}


bool Board::isBlackWin() {
    return (this->pawns_b & FINISH_LINE_BLACK) > 0 || this->pawns_w == 0ULL;
}


bool Board::isWhiteWin() {
    return (this->pawns_w & FINISH_LINE_WHITE) > 0 || this->pawns_b == 0ULL;
}

bool Board::isGameEnd() {
    return this->isBlackWin() || this->isWhiteWin();
}

int Board::calculateMaxPoints() {
    return INT16_MAX;
}



/*
56 57 58 59 60 61 62 63
48 49 50 51 52 53 54 55
40 41 42 43 44 45 46 47
32 33 34 35 36 37 38 39
24 25 26 27 28 29 30 31
16 17 18 19 20 21 22 23
8  9  10 11 12 13 14 15
0  1  2  3  4  5  6  7

a  b  c  d  e  f  g  h

*/

std::string Board::game_state_to_string() const {
    std::ostringstream oss;
    oss << this->getWhitePawns() << " " << this->getBlackPawns() << " " << (this->isWhiteTurnFunc()? "1" : "0")<<'\n';
    return oss.str();
}


void Board::overwriteBoard(uint64_t pawns_b, uint64_t pawns_w, bool isWhiteTurn) {
    this->pawns_b = pawns_b;
    this->pawns_w = pawns_w;
    this->isWhiteTurn = isWhiteTurn;
}

void Board::initStartingPosition() {
    this->rows_ = 8;
    this->cols_ = 8;
    this->pawns_w = 0x000000000000FFFFULL;
    this->pawns_b = 0xFFFF000000000000ULL;
    this->isWhiteTurn = true;
}
