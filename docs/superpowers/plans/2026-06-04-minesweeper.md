# Minesweeper C++ Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build and verify a complete SFML Minesweeper desktop game with generated pixel-art visuals, animations, local leaderboard persistence, README, Git setup, and optional GitHub push.

**Architecture:** Implement rule logic in `Board` and persistence in `Leaderboard` so they can be tested without graphics. Implement SFML rendering/input in `Game`, with procedural sprites and particles in `Effects`.

**Tech Stack:** C++17, SFML 2.6, CMake, assert-based C++ test binaries, Git/GitHub CLI.

---

### Task 1: Project Skeleton And Tests

**Files:**
- Create: `CMakeLists.txt`
- Create: `include/Minesweeper/Tile.hpp`
- Create: `include/Minesweeper/Board.hpp`
- Create: `include/Minesweeper/Leaderboard.hpp`
- Create: `tests/test_board.cpp`
- Create: `tests/test_leaderboard.cpp`

- [x] Add CMake targets for `MinesweeperCore`, `Minesweeper`, `test_board`, and `test_leaderboard`.
- [x] Write failing tests that include the public headers and assert the required rule and leaderboard behaviors.
- [x] Run a compile/test command and confirm failure because implementation files are not present.

### Task 2: Core Logic

**Files:**
- Create: `src/Board.cpp`
- Create: `src/Leaderboard.cpp`
- Modify: `include/Minesweeper/Board.hpp`
- Modify: `include/Minesweeper/Leaderboard.hpp`

- [x] Implement difficulty metadata, tile access, seeded board generation, first-click-safe mine placement, reveal flood fill, flag toggling, mine reveal, win/loss state, and counters.
- [x] Implement local score file parsing, saving, sorting, and best-time selection.
- [x] Run the test binaries and confirm they pass.

### Task 3: SFML Game UI

**Files:**
- Create: `include/Minesweeper/Effects.hpp`
- Create: `include/Minesweeper/Game.hpp`
- Create: `src/Effects.cpp`
- Create: `src/Game.cpp`
- Create: `src/main.cpp`

- [x] Generate tile and icon textures at runtime using SFML render textures and simple pixel-style primitives.
- [x] Implement loading/start screen with clickable bomb and scatter animation.
- [x] Implement top bar controls: difficulty dropdown, timer, flags remaining, controls dropdown, leaderboard dropdown, and New Game.
- [x] Implement board input, Shift + click flagging, modals for game over and win, retry, and difficulty changes.
- [x] Save winning times once per completed game.

### Task 4: Docs, Repo, And Verification

**Files:**
- Create: `.gitignore`
- Create: `README.md`
- Create: `scripts/run-macos.sh`

- [x] Document macOS and Windows setup, controls, difficulties, screenshots placeholder, tech stack, and manual GitHub commands.
- [x] Build with CMake when available. If CMake is unavailable, verify core tests and SFML compilation with direct compiler commands.
- [x] Initialize Git, commit the project, check GitHub CLI authentication, and create/push `minesweeper-cpp` when possible.
