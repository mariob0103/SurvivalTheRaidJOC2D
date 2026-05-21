#pragma once

#include <SFML/Graphics.hpp>
#include "Entity.h"
// clasa bullet mosteneste entity la fel ca player si enemy
class Bullet : public Entity {
    static constexpr float RADIUS = 6.f;
    static constexpr float SPEED = 520.f;
    // forma glontului si viteza lui
    sf::CircleShape shape;
    sf::Vector2f velocity;

public:
    // primeste pozitie start si directie
    Bullet(sf::Vector2f position, sf::Vector2f direction);
    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) const override;
    bool isOffScreen(unsigned int windowWidth, unsigned int windowHeight) const;
    sf::Vector2f getPosition() const override;
    float getRadius() const override;
};