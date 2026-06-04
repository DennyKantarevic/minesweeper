#pragma once

#include <SFML/Graphics.hpp>

#include <random>
#include <vector>

namespace minesweeper {

struct Particle {
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float size = 4.0f;
    float age = 0.0f;
    float lifetime = 1.0f;
};

class ParticleSystem {
public:
    void spawnExplosion(sf::Vector2f center, int count, float strength);
    void spawnConfetti(sf::FloatRect bounds, int count);
    void update(float dt);
    void draw(sf::RenderTarget& target) const;
    void clear();
    bool empty() const;

private:
    float randomFloat(float min, float max);

    std::vector<Particle> particles_;
    std::mt19937 rng_{std::random_device{}()};
};

} // namespace minesweeper

