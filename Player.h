#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "Entity.h"
// clasa player mosteneste entity
class Player : public Entity {
    //constante raza viteza, dimensiune
    static constexpr float RADIUS = 22.f;
    static constexpr float SPEED = 260.f;
    static constexpr float DRAW_SIZE = 75.f;
    //textura si sprte player
    std::shared_ptr<sf::Texture> texture;
    sf::Sprite sprite;
    float speed;
    // normalizare vector miscare pt directie
    sf::Vector2f normalize(sf::Vector2f vector) const;

public:
    Player(sf::Vector2f startPosition, const std::string& texturePath);
    //citeste input de la tastatura si misca playerul
    void handleInput(float deltaTime);
    // nu lasa playerul sa iasa din fereastra
    void keepInsideWindow(unsigned int windowWidth, unsigned int windowHeight);

    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) const override;
    // seteaza pozitia playerului folosit la restart
    void setPosition(sf::Vector2f position);
    //metode pentru coliziuni
    sf::Vector2f getPosition() const override;
    float getRadius() const override;
};