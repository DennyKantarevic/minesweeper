#include "Minesweeper/Effects.hpp"

#include <algorithm>
#include <cmath>

namespace minesweeper {

void ParticleSystem::spawnExplosion(sf::Vector2f center, int count, float strength) {
    static const sf::Color colors[] = {
        sf::Color(255, 236, 126),
        sf::Color(255, 142, 72),
        sf::Color(241, 77, 77),
        sf::Color(78, 54, 48),
        sf::Color(255, 255, 255),
    };

    constexpr float pi = 3.1415926535f;
    for (int i = 0; i < count; ++i) {
        const float angle = randomFloat(0.0f, pi * 2.0f);
        const float speed = randomFloat(strength * 0.25f, strength);
        Particle particle;
        particle.position = center;
        particle.velocity = {std::cos(angle) * speed, std::sin(angle) * speed};
        particle.color = colors[i % 5];
        particle.size = randomFloat(3.0f, 9.0f);
        particle.lifetime = randomFloat(0.45f, 1.2f);
        particles_.push_back(particle);
    }
}

void ParticleSystem::spawnConfetti(sf::FloatRect bounds, int count) {
    static const sf::Color colors[] = {
        sf::Color(83, 220, 184),
        sf::Color(255, 209, 102),
        sf::Color(239, 71, 111),
        sf::Color(91, 192, 235),
        sf::Color(255, 255, 255),
    };

    for (int i = 0; i < count; ++i) {
        Particle particle;
        particle.position = {
            randomFloat(bounds.left, bounds.left + bounds.width),
            randomFloat(bounds.top, bounds.top + bounds.height)
        };
        particle.velocity = {randomFloat(-80.0f, 80.0f), randomFloat(-220.0f, -80.0f)};
        particle.color = colors[i % 5];
        particle.size = randomFloat(4.0f, 8.0f);
        particle.lifetime = randomFloat(1.2f, 2.2f);
        particles_.push_back(particle);
    }
}

void ParticleSystem::update(float dt) {
    for (Particle& particle : particles_) {
        particle.age += dt;
        particle.velocity.y += 360.0f * dt;
        particle.position += particle.velocity * dt;
    }

    particles_.erase(
        std::remove_if(particles_.begin(), particles_.end(), [](const Particle& particle) {
            return particle.age >= particle.lifetime;
        }),
        particles_.end());
}

void ParticleSystem::draw(sf::RenderTarget& target) const {
    sf::RectangleShape square;
    for (const Particle& particle : particles_) {
        const float alphaRatio = std::max(0.0f, 1.0f - particle.age / particle.lifetime);
        sf::Color color = particle.color;
        color.a = static_cast<sf::Uint8>(255.0f * alphaRatio);

        square.setSize({particle.size, particle.size});
        square.setOrigin(particle.size * 0.5f, particle.size * 0.5f);
        square.setPosition(particle.position);
        square.setRotation(particle.age * 360.0f);
        square.setFillColor(color);
        target.draw(square);
    }
}

void ParticleSystem::clear() {
    particles_.clear();
}

bool ParticleSystem::empty() const {
    return particles_.empty();
}

float ParticleSystem::randomFloat(float min, float max) {
    std::uniform_real_distribution<float> dist(min, max);
    return dist(rng_);
}

} // namespace minesweeper

