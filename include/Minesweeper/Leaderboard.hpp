#pragma once

#include "Minesweeper/Board.hpp"

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

namespace minesweeper {

struct Score {
    Difficulty difficulty = Difficulty::Easy;
    int seconds = 0;
    std::string marker;
};

class Leaderboard {
public:
    explicit Leaderboard(std::filesystem::path filePath = "leaderboard.txt");

    void addScore(Difficulty difficulty, int seconds);
    std::vector<Score> bestTimes(Difficulty difficulty, std::size_t limit = 5) const;
    const std::vector<Score>& scores() const;
    void reload();
    const std::filesystem::path& filePath() const;

private:
    void save() const;

    std::filesystem::path filePath_;
    std::vector<Score> scores_;
};

} // namespace minesweeper

