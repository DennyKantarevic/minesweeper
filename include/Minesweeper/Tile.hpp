#pragma once

namespace minesweeper {

struct Tile {
    bool hasMine = false;
    bool revealed = false;
    bool flagged = false;
    bool exploded = false;
    int adjacentMines = 0;
};

} // namespace minesweeper

