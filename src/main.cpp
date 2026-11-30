#include "game/Game.h"

#include <exception>
#include <iostream>

int main() {
    try {
        Game game;
        return game.run() ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << "Fatal error: " << error.what() << '\n';
        return 1;
    }
}
