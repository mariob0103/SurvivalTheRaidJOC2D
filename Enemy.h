#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "Entity.h"
#include "ValueLimiter.h"

class Enemy : public Entity {
    std::shared_ptr<sf::Texture> texture;
    sf::Sprite sprite;

    float speed;
    float radius;
    ValueLimiter<int> health; // clasa template pentru a limita valorile SA NU SCADA VIATA SUB 0
    sf::Vector2f targetPosition;
    int scoreValue;

public:
    Enemy(
        sf::Vector2f position,
        float enemyRadius,
        float enemySpeed,
        const std::string& texturePath,
        int enemyHealth,
        int enemyScoreValue
    );

    void setTargetPosition(sf::Vector2f target); // pozitie tinta
    void takeDamage(int damage); // scade viata
    bool isDead() const; // verifica daca viata=0
    int getScoreValue() const; // pt punctaj
    // metode suprascrise din clasa entity
    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) const override;
    // metode pentru coliziuni
    sf::Vector2f getPosition() const override;
    float getRadius() const override;
};