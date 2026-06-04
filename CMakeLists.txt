cmake_minimum_required(VERSION 3.16)
project(MinesweeperCpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(APPLE AND EXISTS "/opt/homebrew/opt/sfml@2")
    list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/sfml@2")
endif()

find_package(SFML 2.5 COMPONENTS graphics window system QUIET)

if(NOT SFML_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.2
    )
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(SFML)
endif()

add_library(MinesweeperCore
    src/Board.cpp
    src/Leaderboard.cpp
)

target_include_directories(MinesweeperCore
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

add_executable(Minesweeper
    src/main.cpp
    src/Game.cpp
    src/Effects.cpp
)

target_link_libraries(Minesweeper
    PRIVATE
        MinesweeperCore
        sfml-graphics
        sfml-window
        sfml-system
)

enable_testing()

add_executable(test_board tests/test_board.cpp)
target_link_libraries(test_board PRIVATE MinesweeperCore)
add_test(NAME BoardRules COMMAND test_board)

add_executable(test_leaderboard tests/test_leaderboard.cpp)
target_link_libraries(test_leaderboard PRIVATE MinesweeperCore)
add_test(NAME Leaderboard COMMAND test_leaderboard)
