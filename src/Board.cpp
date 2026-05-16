#include "Board.h"

#include <iostream>
#include <utility>

namespace reversi {

Board::Board() {
    reset();
}

void Board::reset() {
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            cells[r][c] = EMPTY;
        }
    }

    // Стандартная начальная позиция Reversi.
    // По координатам на экране:
    // d5 и e4 — черные, d4 и e5 — белые.
    cells[3][3] = BLACK;
    cells[3][4] = WHITE;
    cells[4][3] = WHITE;
    cells[4][4] = BLACK;
}

char Board::opponent(char player) {
    return (player == BLACK) ? WHITE : BLACK;
}

bool Board::inBounds(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}

std::string Board::moveToString(const Move& move) {
    if (!move.exists) {
        return "нет хода";
    }

    char colChar = static_cast<char>('a' + move.col);
    int visibleRow = SIZE - move.row;

    return std::string(1, colChar) + std::to_string(visibleRow);
 
}

char Board::getCell(int row, int col) const {
    return cells[row][col];
}

bool Board::isLegalMove(char player, int row, int col) const {
    if (!inBounds(row, col) || cells[row][col] != EMPTY) {
        return false;
    }

    char enemy = opponent(player);

    static const int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static const int dc[8] = {-1,  0,  1,-1, 1,-1, 0, 1};

    for (int d = 0; d < 8; ++d) {
        int r = row + dr[d];
        int c = col + dc[d];

        bool seenEnemy = false;

        // После новой фишки в направлении d должна идти хотя бы одна фишка соперника.
        while (inBounds(r, c) && cells[r][c] == enemy) {
            seenEnemy = true;
            r += dr[d];
            c += dc[d];
        }

        // Затем должна встретиться своя фишка. Тогда ход допустим.
        if (seenEnemy && inBounds(r, c) && cells[r][c] == player) {
            return true;
        }
    }

    return false;
}

std::vector<Move> Board::getLegalMoves(char player) const {
    std::vector<Move> moves;

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (isLegalMove(player, r, c)) {
                moves.emplace_back(r, c, true);
            }
        }
    }

    return moves;
}

bool Board::hasLegalMove(char player) const {
    return !getLegalMoves(player).empty();
}

bool Board::isGameOver() const {
    return !hasLegalMove(BLACK) && !hasLegalMove(WHITE);
}

void Board::makeMove(char player, const Move& move) {
    if (!move.exists || !isLegalMove(player, move.row, move.col)) {
        return;
    }

    cells[move.row][move.col] = player;

    char enemy = opponent(player);

    static const int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static const int dc[8] = {-1,  0,  1,-1, 1,-1, 0, 1};

    for (int d = 0; d < 8; ++d) {
        int r = move.row + dr[d];
        int c = move.col + dc[d];

        std::vector<std::pair<int, int>> toFlip;

        // Собираем фишки соперника, которые потенциально будут перевёрнуты.
        while (inBounds(r, c) && cells[r][c] == enemy) {
            toFlip.push_back({r, c});
            r += dr[d];
            c += dc[d];
        }

        // Если цепочка фишек соперника замкнулась нашей фишкой,
        // все собранные фишки меняют цвет.
        if (!toFlip.empty() && inBounds(r, c) && cells[r][c] == player) {
            for (const auto& cell : toFlip) {
                cells[cell.first][cell.second] = player;
            }
        }
    }
}

Board Board::applyMove(char player, const Move& move) const {
    Board copy = *this;
    copy.makeMove(player, move);
    return copy;
}

int Board::countDiscs(char player) const {
    int count = 0;

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (cells[r][c] == player) {
                ++count;
            }
        }
    }

    return count;
}

int Board::countCorners(char player) const {
    int count = 0;

    if (cells[0][0] == player) ++count;
    if (cells[0][7] == player) ++count;
    if (cells[7][0] == player) ++count;
    if (cells[7][7] == player) ++count;

    return count;
}

int Board::positionalScore(char player) const {
    static const int W[SIZE][SIZE] = {
        {100, -20, 10,  5,  5, 10, -20, 100},
        {-20, -50, -2, -2, -2, -2, -50, -20},
        { 10,  -2, -1, -1, -1, -1,  -2,  10},
        {  5,  -2, -1, -1, -1, -1,  -2,   5},
        {  5,  -2, -1, -1, -1, -1,  -2,   5},
        { 10,  -2, -1, -1, -1, -1,  -2,  10},
        {-20, -50, -2, -2, -2, -2, -50, -20},
        {100, -20, 10,  5,  5, 10, -20, 100}
    };

    int score = 0;

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (cells[r][c] == player) {
                score += W[r][c];
            }
        }
    }

    return score;
}

void Board::print(const std::vector<Move>& hints) const {
    bool hint[SIZE][SIZE] = {};

    for (const Move& move : hints) {
        if (move.exists && inBounds(move.row, move.col)) {
            hint[move.row][move.col] = true;
        }
    }

    std::cout << "\n    a b c d e f g h\n";
    std::cout << "  +-----------------+\n";

    for (int r = 0; r < SIZE; ++r) {
        int visibleRow = SIZE - r;
        std::cout << visibleRow << " | ";

        for (int c = 0; c < SIZE; ++c) {
            if (cells[r][c] == EMPTY && hint[r][c]) {
                std::cout << "* ";
            } else {
                std::cout << cells[r][c] << ' ';
            }
        }

        std::cout << "| " << visibleRow << '\n';
    }

    std::cout << "  +-----------------+\n";
    std::cout << "    a b c d e f g h\n\n";
}

} // namespace reversi
