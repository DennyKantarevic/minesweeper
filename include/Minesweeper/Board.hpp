#pragma once

#include "Minesweeper/Tile.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace minesweeper {

enum class Difficulty {
    Easy,
    Medium,
    Hard,
};

struct DifficultyConfig {
    Difficulty difficulty = Difficulty::Easy;
    std::string name = "Easy";
    int width = 9;
    int height = 9;
    int mines = 10;
};

struct Cell {
    int x = 0;
    int y = 0;
};

enum class RevealResult {
    Ignored,
    Revealed,
    HitMine,
    Won,
};

DifficultyConfig configForDifficulty(Difficulty difficulty);
std::string difficultyName(Difficulty difficulty);
Difficulty difficultyFromName(const std::string& name);

class Board {
public:
    explicit Board(Difficulty difficulty = Difficulty::Easy);
    Board(Difficulty difficulty, std::uint32_t seed);
    Board(DifficultyConfig config, std::uint32_t seed);
    Board(DifficultyConfig config, const std::vector<Cell>& mines);

    void reset(Difficulty difficulty);
    void reset(Difficulty difficulty, std::uint32_t seed);

    RevealResult reveal(int x, int y);
    bool toggleFlag(int x, int y);
    void revealAllMines(int explodedX = -1, int explodedY = -1);

    const Tile& at(int x, int y) const;
    Tile& at(int x, int y);

    bool inBounds(int x, int y) const;
    int width() const;
    int height() const;
    int mineCount() const;
    int flagsPlaced() const;
    int flagsRemaining() const;
    int revealedSafeTiles() const;
    int totalSafeTiles() const;
    bool generated() const;
    bool gameOver() const;
    bool won() const;
    Difficulty difficulty() const;
    const DifficultyConfig& config() const;

private:
    int index(int x, int y) const;
    void clearTiles();
    void generate(int safeX, int safeY);
    void applyMines(const std::vector<Cell>& mines);
    void computeAdjacency();
    int countAdjacentMines(int x, int y) const;
    std::vector<Cell> neighbors(int x, int y) const;
    void revealEmptyRegion(int startX, int startY);
    bool isSafeZone(int x, int y, int safeX, int safeY) const;
    void updateWinState();

    DifficultyConfig config_;
    std::vector<Tile> tiles_;
    std::uint32_t seed_ = 0;
    bool generated_ = false;
    bool gameOver_ = false;
    bool won_ = false;
    int flagsPlaced_ = 0;
    int revealedSafeTiles_ = 0;
};

} // namespace minesweeper

