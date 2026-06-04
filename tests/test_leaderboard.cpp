#include "Minesweeper/Leaderboard.hpp"

#include <cassert>
#include <filesystem>

using namespace minesweeper;

static void leaderboard_saves_and_sorts_by_difficulty() {
    const std::filesystem::path file = "test_leaderboard_tmp.txt";
    std::filesystem::remove(file);

    {
        Leaderboard leaderboard(file);
        leaderboard.addScore(Difficulty::Easy, 42);
        leaderboard.addScore(Difficulty::Easy, 18);
        leaderboard.addScore(Difficulty::Medium, 77);
    }

    Leaderboard loaded(file);
    const auto easy = loaded.bestTimes(Difficulty::Easy, 5);
    const auto medium = loaded.bestTimes(Difficulty::Medium, 5);

    assert(easy.size() == 2);
    assert(easy[0].seconds == 18);
    assert(easy[1].seconds == 42);
    assert(medium.size() == 1);
    assert(medium[0].seconds == 77);

    std::filesystem::remove(file);
}

static void leaderboard_respects_limit() {
    const std::filesystem::path file = "test_leaderboard_limit_tmp.txt";
    std::filesystem::remove(file);

    Leaderboard leaderboard(file);
    leaderboard.addScore(Difficulty::Hard, 91);
    leaderboard.addScore(Difficulty::Hard, 12);
    leaderboard.addScore(Difficulty::Hard, 45);

    const auto hard = leaderboard.bestTimes(Difficulty::Hard, 2);

    assert(hard.size() == 2);
    assert(hard[0].seconds == 12);
    assert(hard[1].seconds == 45);

    std::filesystem::remove(file);
}

int main() {
    leaderboard_saves_and_sorts_by_difficulty();
    leaderboard_respects_limit();
    return 0;
}

