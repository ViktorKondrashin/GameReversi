#pragma once

#include "Board.h"

namespace reversi {

// Оценочная функция позиции.
// Возвращает число: чем больше значение, тем лучше позиция для player.
class Evaluator {
public:
    static int evaluate(const Board& board, char player);
};

} // namespace reversi
