#include "Minesweeper/Leaderboard.hpp"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <sstream>
#include <utility>

namespace minesweeper {

namespace {

std::string makeMarker() {
    const auto now = std::chrono::system_clock::now();
    const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(
        now.time_since_epoch()).count();
    return "run-" + std::to_string(seconds);
}

bool parseLine(const std::string& line, Score& score) {
    std::stringstream stream(line);
    std::string difficulty;
    std::string seconds;
    std::string marker;

    if (!std::getline(stream, difficulty, '|')) {
        return false;
    }
    if (!std::getline(stream, seconds, '|')) {
        return false;
    }
    if (!std::getline(stream, marker)) {
        marker = "";
    }

    try {
        score.difficulty = difficultyFromName(difficulty);
        score.seconds = std::stoi(seconds);
        score.marker = marker;
    } catch (...) {
        return false;
    }

    return score.seconds >= 0;
}

} // namespace

Leaderboard::Leaderboard(std::filesystem::path filePath)
    : filePath_(std::move(filePath)) {
    reload();
}

void Leaderboard::addScore(Difficulty difficulty, int seconds) {
    if (seconds < 0) {
        return;
    }

    scores_.push_back({difficulty, seconds, makeMarker()});
    save();
}

std::vector<Score> Leaderboard::bestTimes(Difficulty difficulty, std::size_t limit) const {
    std::vector<Score> filtered;
    for (const Score& score : scores_) {
        if (score.difficulty == difficulty) {
            filtered.push_back(score);
        }
    }

    std::sort(filtered.begin(), filtered.end(), [](const Score& left, const Score& right) {
        return left.seconds < right.seconds;
    });

    if (filtered.size() > limit) {
        filtered.resize(limit);
    }
    return filtered;
}

const std::vector<Score>& Leaderboard::scores() const {
    return scores_;
}

void Leaderboard::reload() {
    scores_.clear();

    std::ifstream input(filePath_);
    if (!input) {
        return;
    }

    std::string line;
    while (std::getline(input, line)) {
        if (line.empty()) {
            continue;
        }
        Score score;
        if (parseLine(line, score)) {
            scores_.push_back(score);
        }
    }
}

const std::filesystem::path& Leaderboard::filePath() const {
    return filePath_;
}

void Leaderboard::save() const {
    if (filePath_.has_parent_path()) {
        std::filesystem::create_directories(filePath_.parent_path());
    }

    std::ofstream output(filePath_, std::ios::trunc);
    for (const Score& score : scores_) {
        output << difficultyName(score.difficulty) << '|'
               << score.seconds << '|'
               << score.marker << '\n';
    }
}

} // namespace minesweeper
