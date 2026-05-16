#pragma once

namespace reversi {

constexpr char EMPTY = '.';
constexpr char BLACK = 'B';
constexpr char WHITE = 'W';

// Один ход игрока.
// row и col — внутренние координаты массива от 0 до 7.
struct Move {
    int row;
    int col;
    bool exists;

    Move(int r = -1, int c = -1, bool e = false)
        : row(r), col(c), exists(e) {}
};

// Результат выбора хода компьютером.
// Хранит сам ход, числовую оценку и признак наличия хода.
struct BestMove {
    Move move;
    int score;
    bool exists;

    BestMove(Move m = Move(), int s = 0, bool e = false)
        : move(m), score(s), exists(e) {}
};

} // namespace reversi
