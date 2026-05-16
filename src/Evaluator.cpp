#include "Evaluator.h"

namespace reversi {

int Evaluator::evaluate(const Board& board, char player) {
    char enemy = Board::opponent(player);

    int myDiscs = board.countDiscs(player);
    int enemyDiscs = board.countDiscs(enemy);

    int myMoves = static_cast<int>(board.getLegalMoves(player).size());
    int enemyMoves = static_cast<int>(board.getLegalMoves(enemy).size());

    int myCorners = board.countCorners(player);
    int enemyCorners = board.countCorners(enemy);

    int myPosition = board.positionalScore(player);
    int enemyPosition = board.positionalScore(enemy);

    // В конце игры главным становится фактический итог по фишкам.
    if (board.isGameOver()) {
        int diff = myDiscs - enemyDiscs;

        if (diff > 0) return 100000 + diff;
        if (diff < 0) return -100000 + diff;
        return 0;
    }

    int discDiff = myDiscs - enemyDiscs;
    int mobilityDiff = myMoves - enemyMoves;
    int cornerDiff = myCorners - enemyCorners;
    int positionDiff = myPosition - enemyPosition;

    // Чем больше результат, тем лучше позиция для player.
    return 10 * mobilityDiff
         + 25 * cornerDiff
         + 2  * positionDiff
         + 1  * discDiff;
}

} // namespace reversi
