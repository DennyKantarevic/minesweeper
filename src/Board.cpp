#include "Minesweeper/Board.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <queue>
#include <random>
#include <stdexcept>
#include <utility>

namespace minesweeper {

DifficultyConfig configForDifficulty(Difficulty difficulty) {
    switch (difficulty) {
        case Difficulty::Easy:
            return {Difficulty::Easy, "Easy", 9, 9, 10};
        case Difficulty::Medium:
            return {Difficulty::Medium, "Medium", 16, 16, 40};
        case Difficulty::Hard:
            return {Difficulty::Hard, "Hard", 30, 16, 99};
    }
    return {Difficulty::Easy, "Easy", 9, 9, 10};
}

std::string difficultyName(Difficulty difficulty) {
    return configForDifficulty(difficulty).name;
}

Difficulty difficultyFromName(const std::string& name) {
    if (name == "Medium") {
        return Difficulty::Medium;
    }
    if (name == "Hard") {
        return Difficulty::Hard;
    }
    return Difficulty::Easy;
}

Board::Board(Difficulty difficulty)
    : Board(difficulty, std::random_device{}()) {}

Board::Board(Difficulty difficulty, std::uint32_t seed)
    : Board(configForDifficulty(difficulty), seed) {}

Board::Board(DifficultyConfig config, std::uint32_t seed)
    : config_(std::move(config)), seed_(seed) {
    clearTiles();
}

Board::Board(DifficultyConfig config, const std::vector<Cell>& mines)
    : config_(std::move(config)), seed_(0), generated_(true) {
    clearTiles();
    applyMines(mines);
}

void Board::reset(Difficulty difficulty) {
    *this = Board(difficulty);
}

void Board::reset(Difficulty difficulty, std::uint32_t seed) {
    *this = Board(difficulty, seed);
}

RevealResult Board::reveal(int x, int y) {
    if (!inBounds(x, y) || gameOver_) {
        return RevealResult::Ignored;
    }

    Tile& tile = at(x, y);
    if (tile.flagged || tile.revealed) {
        return RevealResult::Ignored;
    }

    if (!generated_) {
        generate(x, y);
    }

    Tile& generatedTile = at(x, y);
    if (generatedTile.hasMine) {
        generatedTile.revealed = true;
        generatedTile.exploded = true;
        gameOver_ = true;
        revealAllMines(x, y);
        return RevealResult::HitMine;
    }

    if (generatedTile.adjacentMines == 0) {
        revealEmptyRegion(x, y);
    } else {
        generatedTile.revealed = true;
        ++revealedSafeTiles_;
    }

    updateWinState();
    return won_ ? RevealResult::Won : RevealResult::Revealed;
}

bool Board::toggleFlag(int x, int y) {
    if (!inBounds(x, y) || gameOver_) {
        return false;
    }

    Tile& tile = at(x, y);
    if (tile.revealed) {
        return false;
    }
    if (!tile.flagged && flagsPlaced_ >= mineCount()) {
        return false;
    }

    tile.flagged = !tile.flagged;
    flagsPlaced_ += tile.flagged ? 1 : -1;
    return true;
}

void Board::revealAllMines(int explodedX, int explodedY) {
    for (int y = 0; y < height(); ++y) {
        for (int x = 0; x < width(); ++x) {
            Tile& tile = at(x, y);
            if (tile.hasMine) {
                tile.revealed = true;
                tile.exploded = (x == explodedX && y == explodedY);
            }
        }
    }
}

const Tile& Board::at(int x, int y) const {
    return tiles_.at(index(x, y));
}

Tile& Board::at(int x, int y) {
    return tiles_.at(index(x, y));
}

bool Board::inBounds(int x, int y) const {
    return x >= 0 && y >= 0 && x < width() && y < height();
}

int Board::width() const {
    return config_.width;
}

int Board::height() const {
    return config_.height;
}

int Board::mineCount() const {
    return config_.mines;
}

int Board::flagsPlaced() const {
    return flagsPlaced_;
}

int Board::flagsRemaining() const {
    return std::max(0, mineCount() - flagsPlaced_);
}

int Board::revealedSafeTiles() const {
    return revealedSafeTiles_;
}

int Board::totalSafeTiles() const {
    return width() * height() - mineCount();
}

bool Board::generated() const {
    return generated_;
}

bool Board::gameOver() const {
    return gameOver_;
}

bool Board::won() const {
    return won_;
}

Difficulty Board::difficulty() const {
    return config_.difficulty;
}

const DifficultyConfig& Board::config() const {
    return config_;
}

int Board::index(int x, int y) const {
    return y * width() + x;
}

void Board::clearTiles() {
    if (config_.width <= 0 || config_.height <= 0) {
        throw std::invalid_argument("Board dimensions must be positive");
    }
    tiles_.assign(static_cast<std::size_t>(config_.width * config_.height), Tile{});
    generated_ = false;
    gameOver_ = false;
    won_ = false;
    flagsPlaced_ = 0;
    revealedSafeTiles_ = 0;
}

void Board::generate(int safeX, int safeY) {
    std::vector<Cell> flaggedCells;
    for (int y = 0; y < height(); ++y) {
        for (int x = 0; x < width(); ++x) {
            if (at(x, y).flagged) {
                flaggedCells.push_back({x, y});
            }
        }
    }

    std::vector<Cell> wideCandidates;
    std::vector<Cell> fallbackCandidates;

    for (int y = 0; y < height(); ++y) {
        for (int x = 0; x < width(); ++x) {
            if (x != safeX || y != safeY) {
                fallbackCandidates.push_back({x, y});
            }
            if (!isSafeZone(x, y, safeX, safeY)) {
                wideCandidates.push_back({x, y});
            }
        }
    }

    std::vector<Cell> candidates =
        wideCandidates.size() >= static_cast<std::size_t>(config_.mines)
            ? wideCandidates
            : fallbackCandidates;

    std::mt19937 rng(seed_);
    std::shuffle(candidates.begin(), candidates.end(), rng);

    const auto minesToPlace =
        std::min<std::size_t>(static_cast<std::size_t>(config_.mines), candidates.size());
    candidates.resize(minesToPlace);
    applyMines(candidates);

    for (const Cell& flag : flaggedCells) {
        if (inBounds(flag.x, flag.y) && !at(flag.x, flag.y).revealed && flagsPlaced_ < mineCount()) {
            at(flag.x, flag.y).flagged = true;
            ++flagsPlaced_;
        }
    }
}

void Board::applyMines(const std::vector<Cell>& mines) {
    for (Tile& tile : tiles_) {
        tile = Tile{};
    }

    int placed = 0;
    for (const Cell& mine : mines) {
        if (!inBounds(mine.x, mine.y)) {
            continue;
        }
        Tile& tile = at(mine.x, mine.y);
        if (!tile.hasMine) {
            tile.hasMine = true;
            ++placed;
        }
    }

    config_.mines = placed;
    flagsPlaced_ = 0;
    revealedSafeTiles_ = 0;
    generated_ = true;
    gameOver_ = false;
    won_ = false;
    computeAdjacency();
}

void Board::computeAdjacency() {
    for (int y = 0; y < height(); ++y) {
        for (int x = 0; x < width(); ++x) {
            at(x, y).adjacentMines = countAdjacentMines(x, y);
        }
    }
}

int Board::countAdjacentMines(int x, int y) const {
    int count = 0;
    for (const Cell& cell : neighbors(x, y)) {
        if (at(cell.x, cell.y).hasMine) {
            ++count;
        }
    }
    return count;
}

std::vector<Cell> Board::neighbors(int x, int y) const {
    std::vector<Cell> result;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            const int nx = x + dx;
            const int ny = y + dy;
            if (inBounds(nx, ny)) {
                result.push_back({nx, ny});
            }
        }
    }
    return result;
}

void Board::revealEmptyRegion(int startX, int startY) {
    std::queue<Cell> frontier;
    frontier.push({startX, startY});

    while (!frontier.empty()) {
        const Cell current = frontier.front();
        frontier.pop();

        Tile& tile = at(current.x, current.y);
        if (tile.revealed || tile.flagged || tile.hasMine) {
            continue;
        }

        tile.revealed = true;
        ++revealedSafeTiles_;

        if (tile.adjacentMines != 0) {
            continue;
        }

        for (const Cell& next : neighbors(current.x, current.y)) {
            const Tile& neighbor = at(next.x, next.y);
            if (!neighbor.revealed && !neighbor.flagged && !neighbor.hasMine) {
                frontier.push(next);
            }
        }
    }
}

bool Board::isSafeZone(int x, int y, int safeX, int safeY) const {
    return std::abs(x - safeX) <= 1 && std::abs(y - safeY) <= 1;
}

void Board::updateWinState() {
    if (revealedSafeTiles_ >= totalSafeTiles()) {
        won_ = true;
        gameOver_ = true;
    }
}

} // namespace minesweeper
