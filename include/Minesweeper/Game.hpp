#pragma once

#include "Minesweeper/Board.hpp"
#include "Minesweeper/Effects.hpp"
#include "Minesweeper/Leaderboard.hpp"

#include <SFML/Graphics.hpp>

#include <array>
#include <optional>
#include <string>
#include <vector>

namespace minesweeper {

class Game {
public:
    Game();
    void run();

private:
    enum class Scene {
        Loading,
        Playing,
    };

    enum class Dropdown {
        None,
        Difficulty,
        Controls,
        Leaderboard,
    };

    enum class Modal {
        None,
        Win,
        Loss,
    };

    enum class TileTexture {
        Hidden,
        Revealed,
        Flagged,
        Mine,
        Exploded,
        Count,
    };

    struct Button {
        sf::FloatRect bounds;
        std::string label;
    };

    struct LoadingBox {
        sf::Vector2f basePosition;
        sf::Vector2f position;
        sf::Vector2f velocity;
        float rotation = 0.0f;
        float spin = 0.0f;
        bool scattered = false;
    };

    void processEvents();
    void update(float dt);
    void render();

    void handleMousePress(sf::Vector2f mouse);
    void handleLoadingClick(sf::Vector2f mouse);
    void handlePlayingClick(sf::Vector2f mouse);
    void handleModalClick(sf::Vector2f mouse);
    void handleDropdownClick(sf::Vector2f mouse);
    void handleBoardClick(sf::Vector2f mouse, bool flagMode);

    void startLoadingExplosion();
    void startNewGame(Difficulty difficulty);
    void setDifficulty(Difficulty difficulty);
    void onLoss(int tileX, int tileY);
    void onWin();

    void drawLoading();
    void drawTopBar();
    void drawBoard();
    void drawDropdown();
    void drawModal();

    void drawButton(const Button& button, sf::Color fill, sf::Color outline, bool active = false);
    void drawLabel(const std::string& text, sf::Vector2f position, unsigned size,
                   sf::Color color, bool centered = false);
    void drawPanel(sf::FloatRect bounds, sf::Color fill, sf::Color outline);
    void drawBomb(sf::Vector2f center, float radius, bool lit);
    void drawNumber(int number, sf::Vector2f center, float tileSize);

    bool loadFont();
    void createTextures();
    sf::Texture createTileTexture(TileTexture type);
    void resetLoadingBoxes();
    void updateLayout();
    float tileSizeForDifficulty(Difficulty difficulty) const;
    sf::FloatRect boardBounds() const;
    std::optional<Cell> cellAt(sf::Vector2f mouse) const;
    int elapsedSeconds() const;
    std::string formatTime(int seconds) const;
    bool shiftPressed() const;

    sf::RenderWindow window_;
    sf::Font font_;
    bool fontLoaded_ = false;

    Difficulty difficulty_ = Difficulty::Easy;
    Board board_;
    Leaderboard leaderboard_;
    Scene scene_ = Scene::Loading;
    Dropdown dropdown_ = Dropdown::None;
    Modal modal_ = Modal::None;

    std::array<sf::Texture, static_cast<std::size_t>(TileTexture::Count)> tileTextures_;
    ParticleSystem particles_;
    std::vector<LoadingBox> loadingBoxes_;

    sf::Clock frameClock_;
    sf::Clock gameClock_;
    float loadingAnimation_ = 0.0f;
    bool loadingExploding_ = false;
    bool timerStarted_ = false;
    bool scoreSaved_ = false;
    int finalSeconds_ = 0;

    float tileSize_ = 42.0f;
    float topBarHeight_ = 88.0f;
    sf::Vector2f boardOrigin_{24.0f, 112.0f};
    sf::Vector2u windowSize_{980, 620};

    Button difficultyButton_;
    Button controlsButton_;
    Button leaderboardButton_;
    Button newGameButton_;
    Button retryButton_;
    Button modalDifficultyButton_;
    sf::FloatRect bombBounds_;
};

} // namespace minesweeper

