#pragma once

#include <SFML/Graphics.hpp>
// clasa cea mai mare care este mostenita de celelalte(player,enemy,bullet)
class Entity {
protected:
    sf::Vector2f position;
    float radius;

public:
    virtual ~Entity() = default;

    virtual void update(float deltaTime) = 0;
    virtual void draw(sf::RenderWindow& window) const = 0;

    virtual sf::Vector2f getPosition() const = 0;
    virtual float getRadius() const = 0;
};