# Minesweeper C++

A polished desktop Minesweeper game built in C++ with SFML. It has generated pixel-art sprites, a bomb-click loading screen, animated explosions, multiple difficulties, timer, local leaderboards, controls and leaderboard dropdowns, and retry/difficulty flow after win or loss.

## Features

- Standard Minesweeper rules with first-click-safe mine placement.
- Recursive reveal for empty spaces.
- Flagging with Shift + left click.
- Easy, Medium, and Hard difficulties.
- Animated loading screen with scatter boxes and a bomb.
- Explosion particles and mine reveal on loss.
- Win popup with local score saving.
- Local `leaderboard.txt` grouped by difficulty.
- Procedural arcade/pixel-style tile sprites generated at runtime.
- CMake project layout for macOS and Windows.

## Controls

- Windows: Left click = reveal, Shift + click = flag.
- macOS: Left click = reveal, Shift + click = flag.
- Use the in-game Controls dropdown for the same reference.

## Difficulties

| Difficulty | Board | Mines |
| --- | ---: | ---: |
| Easy | 9 x 9 | 10 |
| Medium | 16 x 16 | 40 |
| Hard | 30 x 16 | 99 |

## Tech Stack

- C++17
- SFML 2.6
- CMake 3.16+
- Local plain-text leaderboard storage

## Build And Run On macOS

Install dependencies:

```bash
brew install cmake sfml@2
```

Build and run:

```bash
mkdir -p build
cd build
cmake .. -DCMAKE_PREFIX_PATH=/opt/homebrew/opt/sfml@2
cmake --build .
./Minesweeper
```

Or from the repo root:

```bash
./scripts/run-macos.sh
```

## Localhost Preview Launcher

This is a native desktop game, so the actual SFML game does not run inside a browser. A static localhost preview/launcher is included for quick local access to the launch command:

```bash
./scripts/serve-preview.sh
```

Then open:

```text
http://127.0.0.1:5173
```

## Build And Run On Windows

Install:

- Visual Studio 2022 with the Desktop development with C++ workload.
- CMake.
- SFML 2.6, either manually from https://www.sfml-dev.org/download.php or through vcpkg.

With vcpkg:

```powershell
vcpkg install sfml:x64-windows
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=C:\path\to\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build build --config Release
.\build\Release\Minesweeper.exe
```

With a manual SFML install, point CMake at the SFML CMake package:

```powershell
cmake -S . -B build -DSFML_DIR=C:\path\to\SFML\lib\cmake\SFML
cmake --build build --config Release
.\build\Release\Minesweeper.exe
```

If Windows cannot find SFML DLLs at runtime, copy the matching SFML `bin` DLLs next to `Minesweeper.exe` or add the SFML `bin` directory to `PATH`.

## Run Tests

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The tests cover board generation, first-click safety, recursive reveal, flagging, win logic, and leaderboard sorting.

## Screenshots

Add screenshots here after running the game locally:

- Loading screen
- Active board
- Game-over popup
- Leaderboard dropdown

## GitHub Push

If GitHub CLI is authenticated, this project can be pushed with:

```bash
gh repo create minesweeper-cpp --public --source=. --remote=origin --push
```

Manual push alternative:

```bash
git remote add origin https://github.com/YOUR_USERNAME/minesweeper-cpp.git
git branch -M main
git push -u origin main
```

## Local Data

Completion times are saved to `leaderboard.txt` in the working directory. That file is ignored by Git so local scores stay local.
