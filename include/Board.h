#pragma once

#include <array>
#include <string>
#include <vector>
#include "ReversiTypes.h"

namespace reversi {

// Класс Board отвечает за игровую доску и правила Reversi:
// - хранит состояние клеток;
// - проверяет допустимость ходов;
// - применяет ход и переворачивает фишки;
// - считает фишки и углы;
// - печатает доску в консоль.
class Board {
public:
    static constexpr int SIZE = 8;

    Board();

    void reset();

    static char opponent(char player);
    static bool inBounds(int row, int col);
    static std::string moveToString(const Move& move);

    char getCell(int row, int col) const;

    bool isLegalMove(char player, int row, int col) const;
    std::vector<Move> getLegalMoves(char player) const;
    bool hasLegalMove(char player) const;
    bool isGameOver() const;

    void makeMove(char player, const Move& move);
    Board applyMove(char player, const Move& move) const;

    int countDiscs(char player) const;
    int countCorners(char player) const;
    int positionalScore(char player) const;

    void print(const std::vector<Move>& hints = {}) const;

private:
    std::array<std::array<char, SIZE>, SIZE> cells{};
};

} // namespace reversi
