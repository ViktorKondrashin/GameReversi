#pragma once

#include "Board.h"
#include "ReversiTypes.h"

namespace reversi {

// Искусственный интеллект для Reversi.
// Использует Minimax с alpha-beta отсечением.
class MinimaxAI {
public:
    static BestMove findBestMove(const Board& board, char aiPlayer, int depth);

private:
    static constexpr int INF = 1000000000;

    static int minimax(
        const Board& board,
        char currentPlayer,
        char aiPlayer,
        int depth,
        int alpha,
        int beta
    );
};

} // namespace reversi
