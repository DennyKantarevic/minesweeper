#include "Minesweeper/Game.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iomanip>
#include <sstream>

namespace minesweeper {

namespace {

constexpr float kTextureSize = 64.0f;

bool contains(const sf::FloatRect& rect, sf::Vector2f point) {
    return rect.contains(point);
}

sf::Color numberColor(int number) {
    static const sf::Color colors[] = {
        sf::Color::White,
        sf::Color(53, 126, 255),
        sf::Color(39, 170, 91),
        sf::Color(238, 80, 80),
        sf::Color(123, 92, 216),
        sf::Color(236, 132, 46),
        sf::Color(28, 180, 190),
        sf::Color(72, 72, 86),
        sf::Color(224, 86, 161),
    };
    return colors[std::clamp(number, 0, 8)];
}

sf::Vector2f centerOf(const sf::FloatRect& rect) {
    return {rect.left + rect.width * 0.5f, rect.top + rect.height * 0.5f};
}

} // namespace

Game::Game()
    : window_(sf::VideoMode(980, 620), "Minesweeper Arcade",
              sf::Style::Titlebar | sf::Style::Close),
      board_(difficulty_),
      leaderboard_("leaderboard.txt") {
    window_.setFramerateLimit(60);
    fontLoaded_ = loadFont();
    updateLayout();
    createTextures();
    resetLoadingBoxes();
}

void Game::run() {
    while (window_.isOpen()) {
        const float dt = frameClock_.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event{};
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }

        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            if (dropdown_ != Dropdown::None) {
                dropdown_ = Dropdown::None;
            } else if (modal_ != Modal::None) {
                modal_ = Modal::None;
            }
        }

        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            const sf::Vector2f mouse = window_.mapPixelToCoords(
                {event.mouseButton.x, event.mouseButton.y});
            handleMousePress(mouse);
        }
    }
}

void Game::update(float dt) {
    particles_.update(dt);

    if (scene_ == Scene::Loading) {
        loadingAnimation_ += dt;
        if (loadingExploding_) {
            for (LoadingBox& box : loadingBoxes_) {
                if (!box.scattered) {
                    continue;
                }
                box.velocity.y += 420.0f * dt;
                box.position += box.velocity * dt;
                box.rotation += box.spin * dt;
            }

            if (loadingAnimation_ > 1.05f) {
                scene_ = Scene::Playing;
                loadingExploding_ = false;
                particles_.clear();
                startNewGame(difficulty_);
            }
        }
    }
}

void Game::render() {
    window_.clear(sf::Color(29, 28, 39));

    if (scene_ == Scene::Loading) {
        drawLoading();
    } else {
        drawTopBar();
        drawBoard();
        drawDropdown();
        drawModal();
    }

    particles_.draw(window_);
    window_.display();
}

void Game::handleMousePress(sf::Vector2f mouse) {
    if (scene_ == Scene::Loading) {
        handleLoadingClick(mouse);
    } else {
        handlePlayingClick(mouse);
    }
}

void Game::handleLoadingClick(sf::Vector2f mouse) {
    if (!loadingExploding_ && contains(bombBounds_, mouse)) {
        startLoadingExplosion();
    }
}

void Game::handlePlayingClick(sf::Vector2f mouse) {
    if (modal_ != Modal::None) {
        handleModalClick(mouse);
        return;
    }

    if (contains(difficultyButton_.bounds, mouse)) {
        dropdown_ = dropdown_ == Dropdown::Difficulty ? Dropdown::None : Dropdown::Difficulty;
        return;
    }
    if (contains(controlsButton_.bounds, mouse)) {
        dropdown_ = dropdown_ == Dropdown::Controls ? Dropdown::None : Dropdown::Controls;
        return;
    }
    if (contains(leaderboardButton_.bounds, mouse)) {
        dropdown_ = dropdown_ == Dropdown::Leaderboard ? Dropdown::None : Dropdown::Leaderboard;
        return;
    }
    if (contains(newGameButton_.bounds, mouse)) {
        startNewGame(difficulty_);
        return;
    }

    if (dropdown_ != Dropdown::None) {
        handleDropdownClick(mouse);
        return;
    }

    handleBoardClick(mouse, shiftPressed());
}

void Game::handleModalClick(sf::Vector2f mouse) {
    if (contains(retryButton_.bounds, mouse)) {
        startNewGame(difficulty_);
        return;
    }

    const sf::FloatRect panel{
        windowSize_.x * 0.5f - 210.0f,
        windowSize_.y * 0.5f - 132.0f,
        420.0f,
        264.0f
    };
    const float optionY = panel.top + 196.0f;
    const std::array<Difficulty, 3> difficulties{
        Difficulty::Easy, Difficulty::Medium, Difficulty::Hard
    };

    for (std::size_t i = 0; i < difficulties.size(); ++i) {
        sf::FloatRect rect{panel.left + 44.0f + static_cast<float>(i) * 112.0f,
                           optionY, 98.0f, 36.0f};
        if (contains(rect, mouse)) {
            setDifficulty(difficulties[i]);
            startNewGame(difficulty_);
            return;
        }
    }
}

void Game::handleDropdownClick(sf::Vector2f mouse) {
    if (dropdown_ == Dropdown::Difficulty) {
        const std::array<Difficulty, 3> difficulties{
            Difficulty::Easy, Difficulty::Medium, Difficulty::Hard
        };
        const sf::FloatRect panel{difficultyButton_.bounds.left,
                                  difficultyButton_.bounds.top + difficultyButton_.bounds.height + 8.0f,
                                  166.0f, 122.0f};
        for (std::size_t i = 0; i < difficulties.size(); ++i) {
            sf::FloatRect rect{panel.left + 8.0f, panel.top + 8.0f + static_cast<float>(i) * 36.0f,
                               panel.width - 16.0f, 32.0f};
            if (contains(rect, mouse)) {
                setDifficulty(difficulties[i]);
                startNewGame(difficulty_);
                dropdown_ = Dropdown::None;
                return;
            }
        }
    }

    dropdown_ = Dropdown::None;
}

void Game::handleBoardClick(sf::Vector2f mouse, bool flagMode) {
    const auto cell = cellAt(mouse);
    if (!cell) {
        return;
    }

    if (flagMode) {
        board_.toggleFlag(cell->x, cell->y);
        return;
    }

    const RevealResult result = board_.reveal(cell->x, cell->y);
    if (result == RevealResult::Ignored) {
        return;
    }

    if (!timerStarted_) {
        gameClock_.restart();
        timerStarted_ = true;
    }

    if (result == RevealResult::HitMine) {
        onLoss(cell->x, cell->y);
    } else if (result == RevealResult::Won) {
        onWin();
    }
}

void Game::startLoadingExplosion() {
    loadingExploding_ = true;
    loadingAnimation_ = 0.0f;
    const sf::Vector2f bombCenter = centerOf(bombBounds_);
    particles_.spawnExplosion(bombCenter, 90, 360.0f);

    for (std::size_t i = 0; i < loadingBoxes_.size(); ++i) {
        LoadingBox& box = loadingBoxes_[i];
        const sf::Vector2f delta = box.position - bombCenter;
        const float distance = std::sqrt(delta.x * delta.x + delta.y * delta.y);
        if (distance > 300.0f) {
            continue;
        }

        const float inv = distance > 0.0f ? 1.0f / distance : 1.0f;
        const sf::Vector2f direction{delta.x * inv, delta.y * inv};
        const float strength = 260.0f + static_cast<float>((i * 37) % 90);
        box.velocity = {direction.x * strength, direction.y * strength - 160.0f};
        box.spin = (i % 2 == 0 ? 140.0f : -140.0f) + static_cast<float>(i % 5) * 24.0f;
        box.scattered = true;
    }
}

void Game::startNewGame(Difficulty difficulty) {
    difficulty_ = difficulty;
    board_ = Board(difficulty_);
    modal_ = Modal::None;
    dropdown_ = Dropdown::None;
    timerStarted_ = false;
    scoreSaved_ = false;
    finalSeconds_ = 0;
    particles_.clear();
    updateLayout();
}

void Game::setDifficulty(Difficulty difficulty) {
    difficulty_ = difficulty;
}

void Game::onLoss(int tileX, int tileY) {
    finalSeconds_ = elapsedSeconds();
    timerStarted_ = false;
    modal_ = Modal::Loss;
    board_.revealAllMines(tileX, tileY);

    const sf::Vector2f center{
        boardOrigin_.x + (static_cast<float>(tileX) + 0.5f) * tileSize_,
        boardOrigin_.y + (static_cast<float>(tileY) + 0.5f) * tileSize_
    };
    particles_.spawnExplosion(center, 120, 420.0f);
}

void Game::onWin() {
    finalSeconds_ = elapsedSeconds();
    timerStarted_ = false;
    modal_ = Modal::Win;

    if (!scoreSaved_) {
        leaderboard_.addScore(difficulty_, finalSeconds_);
        scoreSaved_ = true;
    }
    particles_.spawnConfetti(boardBounds(), 120);
}

void Game::drawLoading() {
    sf::RectangleShape background({static_cast<float>(windowSize_.x), static_cast<float>(windowSize_.y)});
    background.setFillColor(sf::Color(27, 26, 38));
    window_.draw(background);

    drawLabel("MINE SWEEPER", {windowSize_.x * 0.5f, 72.0f}, 42,
              sf::Color(255, 236, 126), true);
    drawLabel("ARCADE FIELD KIT", {windowSize_.x * 0.5f, 116.0f}, 18,
              sf::Color(112, 224, 198), true);

    for (const LoadingBox& box : loadingBoxes_) {
        sf::Sprite sprite(tileTextures_[static_cast<std::size_t>(TileTexture::Hidden)]);
        sprite.setOrigin(kTextureSize * 0.5f, kTextureSize * 0.5f);
        sprite.setScale(0.62f, 0.62f);
        sprite.setPosition(box.position);
        sprite.setRotation(box.rotation);
        window_.draw(sprite);
    }

    const float pulse = 1.0f + std::sin(loadingAnimation_ * 5.0f) * 0.06f;
    drawBomb(centerOf(bombBounds_), 34.0f * pulse, !loadingExploding_);

    drawLabel("READY?", {windowSize_.x * 0.5f, windowSize_.y - 84.0f}, 26,
              sf::Color(255, 255, 255), true);
}

void Game::drawTopBar() {
    sf::RectangleShape top({static_cast<float>(windowSize_.x), topBarHeight_});
    top.setFillColor(sf::Color(36, 35, 49));
    window_.draw(top);

    sf::RectangleShape stripe({static_cast<float>(windowSize_.x), 4.0f});
    stripe.setPosition(0.0f, topBarHeight_ - 4.0f);
    stripe.setFillColor(sf::Color(112, 224, 198));
    window_.draw(stripe);

    difficultyButton_.label = difficultyName(difficulty_) + " v";
    drawButton(difficultyButton_, sf::Color(56, 55, 76), sf::Color(112, 224, 198),
               dropdown_ == Dropdown::Difficulty);

    drawPanel({200.0f, 20.0f, 120.0f, 38.0f}, sf::Color(24, 24, 34), sf::Color(91, 192, 235));
    drawLabel(formatTime(elapsedSeconds()), {260.0f, 39.0f}, 20, sf::Color(255, 255, 255), true);

    drawPanel({336.0f, 20.0f, 130.0f, 38.0f}, sf::Color(24, 24, 34), sf::Color(255, 209, 102));
    drawLabel("FLAGS " + std::to_string(board_.flagsRemaining()), {401.0f, 39.0f}, 18,
              sf::Color(255, 255, 255), true);

    drawButton(controlsButton_, sf::Color(56, 55, 76), sf::Color(239, 71, 111),
               dropdown_ == Dropdown::Controls);
    drawButton(leaderboardButton_, sf::Color(56, 55, 76), sf::Color(255, 209, 102),
               dropdown_ == Dropdown::Leaderboard);
    drawButton(newGameButton_, sf::Color(83, 220, 184), sf::Color(255, 255, 255));
}

void Game::drawBoard() {
    const sf::FloatRect bounds = boardBounds();
    drawPanel({bounds.left - 12.0f, bounds.top - 12.0f, bounds.width + 24.0f, bounds.height + 24.0f},
              sf::Color(45, 45, 58), sf::Color(16, 16, 23));

    const sf::Vector2i pixel = sf::Mouse::getPosition(window_);
    const sf::Vector2f mouse = window_.mapPixelToCoords(pixel);
    const auto hovered = cellAt(mouse);

    for (int y = 0; y < board_.height(); ++y) {
        for (int x = 0; x < board_.width(); ++x) {
            const Tile& tile = board_.at(x, y);
            TileTexture texture = TileTexture::Hidden;
            if (tile.revealed && tile.hasMine) {
                texture = tile.exploded ? TileTexture::Exploded : TileTexture::Mine;
            } else if (tile.revealed) {
                texture = TileTexture::Revealed;
            } else if (tile.flagged) {
                texture = TileTexture::Flagged;
            }

            sf::Sprite sprite(tileTextures_[static_cast<std::size_t>(texture)]);
            sprite.setPosition(boardOrigin_.x + static_cast<float>(x) * tileSize_,
                               boardOrigin_.y + static_cast<float>(y) * tileSize_);
            const float scale = tileSize_ / kTextureSize;
            sprite.setScale(scale, scale);
            window_.draw(sprite);

            if (tile.revealed && !tile.hasMine && tile.adjacentMines > 0) {
                drawNumber(tile.adjacentMines,
                           {boardOrigin_.x + (static_cast<float>(x) + 0.5f) * tileSize_,
                            boardOrigin_.y + (static_cast<float>(y) + 0.49f) * tileSize_},
                           tileSize_);
            }

            if (hovered && hovered->x == x && hovered->y == y && !tile.revealed &&
                modal_ == Modal::None) {
                sf::RectangleShape hover({tileSize_ - 4.0f, tileSize_ - 4.0f});
                hover.setPosition(boardOrigin_.x + static_cast<float>(x) * tileSize_ + 2.0f,
                                  boardOrigin_.y + static_cast<float>(y) * tileSize_ + 2.0f);
                hover.setFillColor(sf::Color(255, 255, 255, 34));
                window_.draw(hover);
            }
        }
    }
}

void Game::drawDropdown() {
    if (dropdown_ == Dropdown::None || modal_ != Modal::None) {
        return;
    }

    if (dropdown_ == Dropdown::Difficulty) {
        const sf::FloatRect panel{difficultyButton_.bounds.left,
                                  difficultyButton_.bounds.top + difficultyButton_.bounds.height + 8.0f,
                                  166.0f, 122.0f};
        drawPanel(panel, sf::Color(31, 30, 43), sf::Color(112, 224, 198));

        const std::array<Difficulty, 3> difficulties{
            Difficulty::Easy, Difficulty::Medium, Difficulty::Hard
        };
        for (std::size_t i = 0; i < difficulties.size(); ++i) {
            Button option{{panel.left + 8.0f, panel.top + 8.0f + static_cast<float>(i) * 36.0f,
                           panel.width - 16.0f, 32.0f},
                          difficultyName(difficulties[i])};
            drawButton(option, difficulties[i] == difficulty_ ? sf::Color(83, 220, 184)
                                                              : sf::Color(48, 47, 64),
                       sf::Color(16, 16, 24));
        }
        return;
    }

    if (dropdown_ == Dropdown::Controls) {
        const sf::FloatRect panel{controlsButton_.bounds.left - 116.0f,
                                  controlsButton_.bounds.top + controlsButton_.bounds.height + 8.0f,
                                  364.0f, 132.0f};
        drawPanel(panel, sf::Color(31, 30, 43), sf::Color(239, 71, 111));
        drawLabel("CONTROLS", {panel.left + 18.0f, panel.top + 14.0f}, 18,
                  sf::Color(255, 209, 102));
        drawLabel("Windows: Left click = reveal", {panel.left + 18.0f, panel.top + 50.0f}, 16,
                  sf::Color(255, 255, 255));
        drawLabel("Windows: Shift + click = flag", {panel.left + 18.0f, panel.top + 76.0f}, 16,
                  sf::Color(255, 255, 255));
        drawLabel("macOS: Left click = reveal, Shift + click = flag",
                  {panel.left + 18.0f, panel.top + 102.0f}, 16,
                  sf::Color(201, 245, 236));
        return;
    }

    if (dropdown_ == Dropdown::Leaderboard) {
        const sf::FloatRect panel{leaderboardButton_.bounds.left - 220.0f,
                                  leaderboardButton_.bounds.top + leaderboardButton_.bounds.height + 8.0f,
                                  456.0f, 236.0f};
        drawPanel(panel, sf::Color(31, 30, 43), sf::Color(255, 209, 102));
        drawLabel("BEST TIMES", {panel.left + 18.0f, panel.top + 14.0f}, 18,
                  sf::Color(255, 209, 102));

        const std::array<Difficulty, 3> difficulties{
            Difficulty::Easy, Difficulty::Medium, Difficulty::Hard
        };
        for (std::size_t col = 0; col < difficulties.size(); ++col) {
            const float x = panel.left + 18.0f + static_cast<float>(col) * 144.0f;
            drawLabel(difficultyName(difficulties[col]), {x, panel.top + 48.0f}, 15,
                      sf::Color(112, 224, 198));
            const auto scores = leaderboard_.bestTimes(difficulties[col], 5);
            if (scores.empty()) {
                drawLabel("--", {x, panel.top + 78.0f}, 15, sf::Color(180, 180, 195));
            }
            for (std::size_t i = 0; i < scores.size(); ++i) {
                drawLabel(std::to_string(i + 1) + ". " + formatTime(scores[i].seconds),
                          {x, panel.top + 78.0f + static_cast<float>(i) * 26.0f},
                          15, sf::Color(255, 255, 255));
            }
        }
    }
}

void Game::drawModal() {
    if (modal_ == Modal::None) {
        return;
    }

    sf::RectangleShape shade({static_cast<float>(windowSize_.x), static_cast<float>(windowSize_.y)});
    shade.setFillColor(sf::Color(8, 8, 12, 178));
    window_.draw(shade);

    const sf::FloatRect panel{
        windowSize_.x * 0.5f - 210.0f,
        windowSize_.y * 0.5f - 132.0f,
        420.0f,
        264.0f
    };
    const bool won = modal_ == Modal::Win;
    drawPanel(panel, sf::Color(37, 36, 50), won ? sf::Color(83, 220, 184)
                                                 : sf::Color(239, 71, 111));

    drawLabel(won ? "YOU WIN" : "GAME OVER", {panel.left + panel.width * 0.5f, panel.top + 42.0f},
              34, won ? sf::Color(83, 220, 184) : sf::Color(255, 119, 119), true);
    drawLabel("TIME " + formatTime(finalSeconds_), {panel.left + panel.width * 0.5f, panel.top + 86.0f},
              20, sf::Color(255, 255, 255), true);

    retryButton_ = {{panel.left + 130.0f, panel.top + 120.0f, 160.0f, 42.0f}, "RETRY"};
    drawButton(retryButton_, sf::Color(83, 220, 184), sf::Color(255, 255, 255));

    drawLabel("CHANGE DIFFICULTY", {panel.left + panel.width * 0.5f, panel.top + 182.0f},
              15, sf::Color(255, 209, 102), true);

    const std::array<Difficulty, 3> difficulties{
        Difficulty::Easy, Difficulty::Medium, Difficulty::Hard
    };
    for (std::size_t i = 0; i < difficulties.size(); ++i) {
        Button option{{panel.left + 44.0f + static_cast<float>(i) * 112.0f,
                       panel.top + 196.0f, 98.0f, 36.0f},
                      difficultyName(difficulties[i])};
        drawButton(option, difficulties[i] == difficulty_ ? sf::Color(255, 209, 102)
                                                          : sf::Color(54, 53, 70),
                   sf::Color(18, 18, 26));
    }
}

void Game::drawButton(const Button& button, sf::Color fill, sf::Color outline, bool active) {
    drawPanel(button.bounds, fill, outline);
    if (active) {
        sf::RectangleShape accent({button.bounds.width - 8.0f, 4.0f});
        accent.setPosition(button.bounds.left + 4.0f, button.bounds.top + button.bounds.height - 7.0f);
        accent.setFillColor(sf::Color(255, 255, 255, 180));
        window_.draw(accent);
    }
    drawLabel(button.label, centerOf(button.bounds), 17, sf::Color(255, 255, 255), true);
}

void Game::drawLabel(const std::string& text, sf::Vector2f position, unsigned size,
                     sf::Color color, bool centered) {
    if (!fontLoaded_) {
        return;
    }

    sf::Text label(text, font_, size);
    label.setFillColor(color);
    label.setStyle(sf::Text::Bold);
    if (centered) {
        const sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin(bounds.left + bounds.width * 0.5f,
                        bounds.top + bounds.height * 0.5f);
    }
    label.setPosition(position);
    window_.draw(label);
}

void Game::drawPanel(sf::FloatRect bounds, sf::Color fill, sf::Color outline) {
    sf::RectangleShape shadow({bounds.width, bounds.height});
    shadow.setPosition(bounds.left + 4.0f, bounds.top + 4.0f);
    shadow.setFillColor(sf::Color(0, 0, 0, 70));
    window_.draw(shadow);

    sf::RectangleShape panel({bounds.width, bounds.height});
    panel.setPosition(bounds.left, bounds.top);
    panel.setFillColor(fill);
    panel.setOutlineColor(outline);
    panel.setOutlineThickness(2.0f);
    window_.draw(panel);
}

void Game::drawBomb(sf::Vector2f center, float radius, bool lit) {
    sf::CircleShape body(radius);
    body.setOrigin(radius, radius);
    body.setPosition(center);
    body.setFillColor(sf::Color(31, 30, 35));
    body.setOutlineColor(lit ? sf::Color(255, 209, 102) : sf::Color(118, 118, 130));
    body.setOutlineThickness(4.0f);
    window_.draw(body);

    sf::CircleShape shine(radius * 0.24f);
    shine.setOrigin(radius * 0.24f, radius * 0.24f);
    shine.setPosition(center.x - radius * 0.32f, center.y - radius * 0.28f);
    shine.setFillColor(sf::Color(255, 255, 255, 70));
    window_.draw(shine);

    sf::RectangleShape fuse({radius * 0.22f, radius * 0.72f});
    fuse.setOrigin(radius * 0.11f, radius * 0.66f);
    fuse.setPosition(center.x + radius * 0.52f, center.y - radius * 0.56f);
    fuse.setRotation(38.0f);
    fuse.setFillColor(sf::Color(128, 84, 54));
    window_.draw(fuse);

    if (lit) {
        sf::CircleShape spark(radius * 0.13f);
        spark.setOrigin(radius * 0.13f, radius * 0.13f);
        spark.setPosition(center.x + radius * 0.88f, center.y - radius * 0.92f);
        spark.setFillColor(sf::Color(255, 236, 126));
        window_.draw(spark);
    }
}

void Game::drawNumber(int number, sf::Vector2f center, float tileSize) {
    drawLabel(std::to_string(number), center, static_cast<unsigned>(tileSize * 0.58f),
              numberColor(number), true);
}

bool Game::loadFont() {
    const std::vector<std::string> candidates = {
        "assets/arcade.ttf",
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/System/Library/Fonts/SFNS.ttf",
        "C:/Windows/Fonts/segoeuib.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
    };

    for (const std::string& path : candidates) {
        if (std::filesystem::exists(path) && font_.loadFromFile(path)) {
            return true;
        }
    }
    return false;
}

void Game::createTextures() {
    for (std::size_t i = 0; i < tileTextures_.size(); ++i) {
        tileTextures_[i] = createTileTexture(static_cast<TileTexture>(i));
        tileTextures_[i].setSmooth(false);
    }
}

sf::Texture Game::createTileTexture(TileTexture type) {
    sf::RenderTexture renderTexture;
    renderTexture.create(static_cast<unsigned>(kTextureSize), static_cast<unsigned>(kTextureSize));
    renderTexture.clear(sf::Color::Transparent);

    sf::RectangleShape base({60.0f, 60.0f});
    base.setPosition(2.0f, 2.0f);
    base.setOutlineThickness(0.0f);

    if (type == TileTexture::Hidden || type == TileTexture::Flagged) {
        base.setFillColor(sf::Color(71, 187, 169));
        renderTexture.draw(base);

        sf::RectangleShape top({56.0f, 8.0f});
        top.setPosition(4.0f, 4.0f);
        top.setFillColor(sf::Color(126, 232, 210));
        renderTexture.draw(top);

        sf::RectangleShape side({8.0f, 52.0f});
        side.setPosition(52.0f, 8.0f);
        side.setFillColor(sf::Color(42, 129, 124));
        renderTexture.draw(side);

        sf::RectangleShape pixel({8.0f, 8.0f});
        pixel.setPosition(14.0f, 16.0f);
        pixel.setFillColor(sf::Color(255, 255, 255, 48));
        renderTexture.draw(pixel);
    } else if (type == TileTexture::Exploded) {
        base.setFillColor(sf::Color(238, 80, 80));
        renderTexture.draw(base);
        sf::RectangleShape flare({46.0f, 46.0f});
        flare.setPosition(9.0f, 9.0f);
        flare.setFillColor(sf::Color(255, 209, 102));
        flare.setRotation(12.0f);
        renderTexture.draw(flare);
    } else {
        base.setFillColor(sf::Color(226, 218, 188));
        renderTexture.draw(base);
        sf::RectangleShape inset({50.0f, 50.0f});
        inset.setPosition(7.0f, 7.0f);
        inset.setFillColor(sf::Color(242, 235, 204));
        renderTexture.draw(inset);
    }

    if (type == TileTexture::Flagged) {
        sf::RectangleShape pole({5.0f, 34.0f});
        pole.setPosition(28.0f, 18.0f);
        pole.setFillColor(sf::Color(66, 58, 67));
        renderTexture.draw(pole);

        sf::ConvexShape flag;
        flag.setPointCount(3);
        flag.setPoint(0, {32.0f, 16.0f});
        flag.setPoint(1, {50.0f, 24.0f});
        flag.setPoint(2, {32.0f, 34.0f});
        flag.setFillColor(sf::Color(239, 71, 111));
        renderTexture.draw(flag);

        sf::RectangleShape foot({22.0f, 5.0f});
        foot.setPosition(20.0f, 50.0f);
        foot.setFillColor(sf::Color(66, 58, 67));
        renderTexture.draw(foot);
    }

    if (type == TileTexture::Mine || type == TileTexture::Exploded) {
        sf::CircleShape mine(15.0f);
        mine.setOrigin(15.0f, 15.0f);
        mine.setPosition(32.0f, 34.0f);
        mine.setFillColor(sf::Color(31, 30, 35));
        renderTexture.draw(mine);

        for (int i = 0; i < 8; ++i) {
            const float angle = static_cast<float>(i) * 3.1415926535f / 4.0f;
            sf::RectangleShape spike({4.0f, 12.0f});
            spike.setOrigin(2.0f, 10.0f);
            spike.setPosition(32.0f + std::cos(angle) * 16.0f,
                              34.0f + std::sin(angle) * 16.0f);
            spike.setRotation(angle * 180.0f / 3.1415926535f);
            spike.setFillColor(sf::Color(31, 30, 35));
            renderTexture.draw(spike);
        }

        sf::CircleShape shine(4.0f);
        shine.setPosition(25.0f, 25.0f);
        shine.setFillColor(sf::Color(255, 255, 255, 90));
        renderTexture.draw(shine);
    }

    renderTexture.display();
    sf::Texture texture = renderTexture.getTexture();
    texture.setSmooth(false);
    return texture;
}

void Game::resetLoadingBoxes() {
    loadingBoxes_.clear();
    const sf::Vector2f center{windowSize_.x * 0.5f, windowSize_.y * 0.52f};
    bombBounds_ = {center.x - 42.0f, center.y - 42.0f, 84.0f, 84.0f};

    constexpr int columns = 9;
    constexpr int rows = 5;
    constexpr float gap = 54.0f;
    const sf::Vector2f origin{center.x - (columns - 1) * gap * 0.5f,
                              center.y - (rows - 1) * gap * 0.5f};

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            sf::Vector2f position{origin.x + static_cast<float>(col) * gap,
                                  origin.y + static_cast<float>(row) * gap};
            const sf::Vector2f delta = position - center;
            if (std::sqrt(delta.x * delta.x + delta.y * delta.y) < 58.0f) {
                continue;
            }
            loadingBoxes_.push_back({position, position, {0.0f, 0.0f}, 0.0f, 0.0f, false});
        }
    }
}

void Game::updateLayout() {
    tileSize_ = tileSizeForDifficulty(difficulty_);
    const float boardWidth = static_cast<float>(board_.width()) * tileSize_;
    const float boardHeight = static_cast<float>(board_.height()) * tileSize_;

    windowSize_.x = static_cast<unsigned>(std::max(980.0f, boardWidth + 56.0f));
    windowSize_.y = static_cast<unsigned>(std::max(620.0f, topBarHeight_ + boardHeight + 52.0f));
    window_.setSize(windowSize_);
    window_.setView(sf::View(sf::FloatRect(0.0f, 0.0f,
                                           static_cast<float>(windowSize_.x),
                                           static_cast<float>(windowSize_.y))));

    boardOrigin_.x = (static_cast<float>(windowSize_.x) - boardWidth) * 0.5f;
    boardOrigin_.y = topBarHeight_ + 28.0f;

    difficultyButton_ = {{20.0f, 20.0f, 160.0f, 38.0f}, difficultyName(difficulty_) + " v"};
    controlsButton_ = {{482.0f, 20.0f, 130.0f, 38.0f}, "CONTROLS"};
    leaderboardButton_ = {{628.0f, 20.0f, 168.0f, 38.0f}, "LEADERBOARD"};
    newGameButton_ = {{static_cast<float>(windowSize_.x) - 148.0f, 20.0f, 128.0f, 38.0f},
                      "NEW GAME"};

    if (scene_ == Scene::Loading) {
        resetLoadingBoxes();
    }
}

float Game::tileSizeForDifficulty(Difficulty difficulty) const {
    switch (difficulty) {
        case Difficulty::Easy:
            return 46.0f;
        case Difficulty::Medium:
            return 32.0f;
        case Difficulty::Hard:
            return 24.0f;
    }
    return 32.0f;
}

sf::FloatRect Game::boardBounds() const {
    return {boardOrigin_.x, boardOrigin_.y,
            static_cast<float>(board_.width()) * tileSize_,
            static_cast<float>(board_.height()) * tileSize_};
}

std::optional<Cell> Game::cellAt(sf::Vector2f mouse) const {
    const sf::FloatRect bounds = boardBounds();
    if (!contains(bounds, mouse)) {
        return std::nullopt;
    }

    const int x = static_cast<int>((mouse.x - boardOrigin_.x) / tileSize_);
    const int y = static_cast<int>((mouse.y - boardOrigin_.y) / tileSize_);
    if (!board_.inBounds(x, y)) {
        return std::nullopt;
    }
    return Cell{x, y};
}

int Game::elapsedSeconds() const {
    if (timerStarted_) {
        return static_cast<int>(gameClock_.getElapsedTime().asSeconds());
    }
    return finalSeconds_;
}

std::string Game::formatTime(int seconds) const {
    const int minutes = seconds / 60;
    const int remaining = seconds % 60;
    std::ostringstream stream;
    stream << std::setw(2) << std::setfill('0') << minutes
           << ':' << std::setw(2) << std::setfill('0') << remaining;
    return stream.str();
}

bool Game::shiftPressed() const {
    return sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
           sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);
}

} // namespace minesweeper
