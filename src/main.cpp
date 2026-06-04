#include "Minesweeper/Game.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        minesweeper::Game game;
        game.run();
    } catch (const std::exception& error) {
        std::cerr << "Minesweeper failed: " << error.what() << '\n';
        return 1;
    }
    return 0;
}

