# Minesweeper C++ Design

## Goal

Build a standalone desktop Minesweeper game in C++ with SFML rendering, polished generated pixel-art visuals, animated start and game-over flows, multiple difficulties, a timer, controls/help UI, and local leaderboards.

## Architecture

The game is split into small classes with clear ownership:

- `Board` owns Minesweeper rules: board size, mine placement, first-click safety, reveal/flag logic, win/loss state, and recursive empty reveal.
- `Tile` is a simple data type for each board cell.
- `Leaderboard` owns local score persistence in `leaderboard.txt`, grouped by difficulty.
- `Effects` owns lightweight particles and loading-screen box scatter animation.
- `Game` owns the SFML window, generated textures, UI layout, input handling, menus, timer display, modal retry flow, and drawing.

## Gameplay

The first reveal generates mines while excluding the clicked cell and its neighbors when possible. Revealing an empty cell flood-fills neighboring empty cells and border numbers. Flagging uses Shift + left click on macOS and Windows. Win state is reached when all non-mine tiles are revealed. Loss state is reached when a revealed tile contains a mine, at which point mines are revealed and an explosion animation starts.

## UI And Visuals

The top bar contains a difficulty dropdown, timer, flags remaining, Controls dropdown, Leaderboard dropdown, and New Game button. The start screen shows a grid of boxes and a clickable bomb; clicking it scatters nearby boxes before entering the board. Tile sprites are generated at runtime with SFML render textures: hidden, revealed, flagged, mine, exploded mine, and number overlays with distinct colors. Win/loss uses centered popups with Retry and difficulty controls.

## Persistence

Scores are saved to a plain local text file named `leaderboard.txt` next to the executable/current working directory. Each line stores difficulty, seconds, and a timestamp-like run marker. The leaderboard panel shows the best five times per difficulty.

## Build And Portability

CMake builds one `Minesweeper` executable and two small unit-test binaries for rule/persistence checks. SFML is found through `find_package`; on macOS the CMake file hints Homebrew `sfml@2`; if not found, CMake can fetch SFML 2.6.2. Windows instructions cover Visual Studio and optional vcpkg.

## Testing

Core behavior is covered with assert-based C++ tests:

- First click never loses and excludes the first-click safe area when space allows.
- Empty reveal expands neighboring tiles.
- Flagging blocks reveals and toggles correctly.
- Win condition fires after all safe cells are revealed.
- Leaderboard saves, loads, sorts, and limits displayed times by difficulty.

