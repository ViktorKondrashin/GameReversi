#include "Game.h"
#include "MinimaxAI.h"

#include <cctype>
#include <iostream>
#include <limits>

namespace reversi {

void Game::run() {
    printHeader();

    board.reset();
    humanPlayer = askHumanColor();
    aiPlayer = Board::opponent(humanPlayer);
    searchDepth = askDepth();

    std::cout << "\nВы играете за: " << playerName(humanPlayer) << '\n';
    std::cout << "Компьютер играет за: " << playerName(aiPlayer) << '\n';

    char currentPlayer = BLACK;

    while (!board.isGameOver()) {
        std::vector<Move> legalMoves = board.getLegalMoves(currentPlayer);

        std::cout << "\n-------------------------------------\n";
        std::cout << "Ходят " << playerName(currentPlayer) << '\n';

        if (currentPlayer == humanPlayer) {
            board.print(legalMoves);
            std::cout << "Символ '*' показывает допустимые ходы.\n";
        } else {
            board.print();
        }

        printScore();

        // Если текущий игрок не имеет допустимых ходов, он пропускает ход.
        if (legalMoves.empty()) {
            std::cout << "У игрока " << playerName(currentPlayer)
                      << " нет допустимых ходов. Ход пропущен.\n";
            currentPlayer = Board::opponent(currentPlayer);
            continue;
        }

        if (currentPlayer == humanPlayer) {
            Move humanMove = askHumanMove(humanPlayer);
            board.makeMove(humanPlayer, humanMove);
            std::cout << "Вы сделали ход: " << Board::moveToString(humanMove) << '\n';
        } else {
            std::cout << "Компьютер думает...\n";

            BestMove aiMove = MinimaxAI::findBestMove(board, aiPlayer, searchDepth);

            if (aiMove.exists) {
                board.makeMove(aiPlayer, aiMove.move);
                std::cout << "Компьютер сделал ход: " << Board::moveToString(aiMove.move) << '\n';
                std::cout << "Оценка выбранного хода: " << aiMove.score << '\n';
            } else {
                std::cout << "Компьютер не имеет допустимых ходов.\n";
            }
        }

        currentPlayer = Board::opponent(currentPlayer);
    }

    printGameResult();
}

bool Game::containsMove(const std::vector<Move>& moves, const Move& target) {
    for (const Move& move : moves) {
        if (move.row == target.row && move.col == target.col) {
            return true;
        }
    }

    return false;
}

bool Game::parseMove(const std::string& input, Move& move) {
    if (input.size() < 2) {
        return false;
    }

    char colChar = static_cast<char>(std::tolower(static_cast<unsigned char>(input[0])));

    if (colChar < 'a' || colChar > 'h') {
        return false;
    }

    std::string rowPart = input.substr(1);

    for (char ch : rowPart) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }

    int visibleRow = std::stoi(rowPart);

    if (visibleRow < 1 || visibleRow > 8) {
        return false;
    }

    int col = colChar - 'a';
    int row = Board::SIZE - visibleRow;

    move = Move(row, col, true);
    return true;
}

std::string Game::playerName(char player) {
    return (player == BLACK) ? "черные (B)" : "белые (W)";
}

char Game::askHumanColor() const {
    while (true) {
        std::cout << "Выберите цвет игрока:\n";
        std::cout << "B - черные, ходят первыми\n";
        std::cout << "W - белые, ходят вторыми\n";
        std::cout << "Ваш выбор: ";

        std::string input;
        std::cin >> input;

        if (input.empty()) {
            continue;
        }

        char ch = static_cast<char>(std::toupper(static_cast<unsigned char>(input[0])));

        if (ch == BLACK || ch == WHITE) {
            return ch;
        }

        std::cout << "Ошибка: введите B или W.\n\n";
    }
}

int Game::askDepth() const {
    while (true) {
        std::cout << "\nВведите глубину поиска Minimax.\n";
        std::cout << "Рекомендуется 3 или 4. Чем больше число, тем дольше думает компьютер.\n";
        std::cout << "Глубина: ";

        int depth;

        if (std::cin >> depth) {
            if (depth < 1) depth = 1;
            if (depth > 8) depth = 8;
            return depth;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Ошибка: нужно ввести целое число.\n";
    }
}

Move Game::askHumanMove(char player) const {
    std::vector<Move> legalMoves = board.getLegalMoves(player);

    while (true) {
        std::cout << "Введите ход, например d3, c4, f5.\n";
        std::cout << "Ваш ход: ";

        std::string input;
        std::cin >> input;

        Move move;

        if (!parseMove(input, move)) {
            std::cout << "Ошибка: неверный формат хода.\n";
            continue;
        }

        if (!containsMove(legalMoves, move)) {
            std::cout << "Ошибка: такой ход недопустим по правилам Reversi.\n";
            continue;
        }

        return move;
    }
}

void Game::printHeader() const {
    std::cout << "=====================================\n";
    std::cout << "       Игра Reversi / Отелло\n";
    std::cout << "       Человек против компьютера\n";
    std::cout << "=====================================\n\n";
}

void Game::printScore() const {
    std::cout << "Счет: B = " << board.countDiscs(BLACK)
              << ", W = " << board.countDiscs(WHITE) << "\n\n";
}

void Game::printGameResult() const {
    std::cout << "\n=====================================\n";
    std::cout << "              Игра окончена\n";
    std::cout << "=====================================\n";

    board.print();

    int blackCount = board.countDiscs(BLACK);
    int whiteCount = board.countDiscs(WHITE);

    std::cout << "Итоговый счет:\n";
    std::cout << "Черные (B): " << blackCount << '\n';
    std::cout << "Белые  (W): " << whiteCount << '\n';

    if (blackCount > whiteCount) {
        std::cout << "Победили черные.\n";
    } else if (whiteCount > blackCount) {
        std::cout << "Победили белые.\n";
    } else {
        std::cout << "Ничья.\n";
    }
}

} // namespace reversi
