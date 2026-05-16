#pragma once

#include <string>
#include <vector>
#include "Board.h"
#include "ReversiTypes.h"

namespace reversi {

// Класс Game отвечает за игровой цикл и взаимодействие с пользователем.
class Game {
public:
    void run();

private:
    Board board;
    char humanPlayer = BLACK;
    char aiPlayer = WHITE;
    int searchDepth = 4;

    static bool containsMove(const std::vector<Move>& moves, const Move& target);
    static bool parseMove(const std::string& input, Move& move);
    static std::string playerName(char player);

    char askHumanColor() const;
    int askDepth() const;
    Move askHumanMove(char player) const;

    void printHeader() const;
    void printScore() const;
    void printGameResult() const;
};

} // namespace reversi
