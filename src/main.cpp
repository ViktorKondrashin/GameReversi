#include "Game.h"
#include <locale>
int main() {
	setlocale(LC_ALL, ".utf8");
    reversi::Game game;
    game.run();
    return 0;
}
