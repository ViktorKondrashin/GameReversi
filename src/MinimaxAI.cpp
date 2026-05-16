#include "MinimaxAI.h"
#include "Evaluator.h"

namespace reversi {

BestMove MinimaxAI::findBestMove(const Board& board, char aiPlayer, int depth) {
    std::vector<Move> moves = board.getLegalMoves(aiPlayer);

    if (moves.empty()) {
        return BestMove(Move(), 0, false);
    }

    Move bestMove = moves[0];
    int bestScore = -INF;
    char enemy = Board::opponent(aiPlayer);

    for (const Move& move : moves) {
        // Проверяем воображаемую позицию после хода компьютера.
        Board nextBoard = board.applyMove(aiPlayer, move);

        // После хода компьютера ход переходит сопернику.
        int score = minimax(nextBoard, enemy, aiPlayer, depth - 1, -INF, INF);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return BestMove(bestMove, bestScore, true);
}

int MinimaxAI::minimax(
    const Board& board,
    char currentPlayer,
    char aiPlayer,
    int depth,
    int alpha,
    int beta
) {
    // Лист дерева поиска: глубина закончилась или игра завершена.
    if (depth <= 0 || board.isGameOver()) {
        return Evaluator::evaluate(board, aiPlayer);
    }

    std::vector<Move> moves = board.getLegalMoves(currentPlayer);
    char nextPlayer = Board::opponent(currentPlayer);

    // В Reversi игрок может пропустить ход, если у него нет допустимых ходов.
    if (moves.empty()) {
        return minimax(board, nextPlayer, aiPlayer, depth - 1, alpha, beta);
    }

    // MAX-уровень: ходит компьютер, поэтому выбираем максимальную оценку.
    if (currentPlayer == aiPlayer) {
        int bestScore = -INF;

        for (const Move& move : moves) {
            Board nextBoard = board.applyMove(currentPlayer, move);
            int score = minimax(nextBoard, nextPlayer, aiPlayer, depth - 1, alpha, beta);

            if (score > bestScore) {
                bestScore = score;
            }

            if (bestScore > alpha) {
                alpha = bestScore;
            }

            // Альфа-бета отсечение: ветка уже не повлияет на итоговый выбор.
            if (alpha >= beta) {
                break;
            }
        }

        return bestScore;
    }

    // MIN-уровень: ходит соперник, поэтому он выбирает худший вариант для компьютера.
    int bestScore = INF;

    for (const Move& move : moves) {
        Board nextBoard = board.applyMove(currentPlayer, move);
        int score = minimax(nextBoard, nextPlayer, aiPlayer, depth - 1, alpha, beta);

        if (score < bestScore) {
            bestScore = score;
        }

        if (bestScore < beta) {
            beta = bestScore;
        }

        if (alpha >= beta) {
            break;
        }
    }

    return bestScore;
}

} // namespace reversi
