#include "Minesweeper/Board.hpp"

#include <cassert>
#include <vector>

using namespace minesweeper;

static void first_click_is_safe() {
    Board board(Difficulty::Easy, 1234);

    auto result = board.reveal(4, 4);

    assert(result == RevealResult::Revealed || result == RevealResult::Won);
    assert(board.generated());
    assert(!board.at(4, 4).hasMine);
    for (int y = 3; y <= 5; ++y) {
        for (int x = 3; x <= 5; ++x) {
            assert(!board.at(x, y).hasMine);
        }
    }
    assert(!board.gameOver());
}

static void empty_reveal_expands_region() {
    DifficultyConfig config{Difficulty::Easy, "Test", 4, 4, 1};
    Board board(config, std::vector<Cell>{{3, 3}});

    auto result = board.reveal(0, 0);

    assert(result == RevealResult::Revealed || result == RevealResult::Won);
    assert(board.at(0, 0).revealed);
    assert(board.at(2, 2).revealed);
    assert(!board.at(3, 3).revealed);
    assert(board.revealedSafeTiles() > 8);
}

static void flags_toggle_and_block_reveals() {
    DifficultyConfig config{Difficulty::Easy, "Test", 2, 2, 1};
    Board board(config, std::vector<Cell>{{1, 1}});

    assert(board.toggleFlag(0, 0));
    assert(board.at(0, 0).flagged);
    assert(board.flagsPlaced() == 1);
    assert(board.reveal(0, 0) == RevealResult::Ignored);
    assert(!board.at(0, 0).revealed);

    assert(board.toggleFlag(0, 0));
    assert(!board.at(0, 0).flagged);
    assert(board.flagsPlaced() == 0);
}

static void flags_survive_first_click_generation() {
    Board board(Difficulty::Easy, 99);

    assert(board.toggleFlag(0, 0));
    assert(board.flagsPlaced() == 1);
    board.reveal(4, 4);

    assert(board.at(0, 0).flagged);
    assert(board.flagsPlaced() == 1);
}

static void flags_remaining_never_goes_negative() {
    DifficultyConfig config{Difficulty::Easy, "Test", 2, 2, 1};
    Board board(config, std::vector<Cell>{{1, 1}});

    assert(board.toggleFlag(0, 0));
    assert(!board.toggleFlag(0, 1));
    assert(board.flagsPlaced() == 1);
    assert(board.flagsRemaining() == 0);
}

static void revealing_last_safe_tile_wins() {
    DifficultyConfig config{Difficulty::Easy, "Test", 2, 1, 1};
    Board board(config, std::vector<Cell>{{1, 0}});

    assert(board.reveal(0, 0) == RevealResult::Won);
    assert(board.won());
    assert(board.gameOver());
}

int main() {
    first_click_is_safe();
    empty_reveal_expands_region();
    flags_toggle_and_block_reveals();
    flags_survive_first_click_generation();
    flags_remaining_never_goes_negative();
    revealing_last_safe_tile_wins();
    return 0;
}
