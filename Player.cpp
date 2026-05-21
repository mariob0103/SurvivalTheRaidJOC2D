#include "Player.h"
#include <cmath>
#include <stdexcept>

Player::Player(sf::Vector2f startPosition, const std::string& texturePath)
    : texture(std::make_shared<sf::Texture>()),
      sprite(*texture),
      speed(SPEED)
{
    // daca imaginea playerului nu poate fi incarcata arunca o exceptie
    if (!texture->loadFromFile(texturePath)) {
        throw std::runtime_error("Nu s-a putut incarca textura playerului: " + texturePath);
    }

    sprite.setTexture(*texture);

    sf::Vector2u textureSize = texture->getSize();
    sprite.setTextureRect(sf::IntRect(
    {0, 0},
    {static_cast<int>(textureSize.x), static_cast<int>(textureSize.y)}
));
    // la fel ca la enemy setez originea in centru
    sprite.setOrigin({
        textureSize.x / 2.f,
        textureSize.y / 2.f
    });
    //redimensionez sprite-ul pentru a avea dimensiunea buna
    sprite.setScale({
        DRAW_SIZE / textureSize.x,
        DRAW_SIZE / textureSize.y
    });

    sprite.setPosition(startPosition);
}
//normalizez un vector pt direectie, asa playerul nu se misca mai repede pe diagonala
sf::Vector2f Player::normalize(sf::Vector2f vector) const {
    float length = std::sqrt(vector.x * vector.x + vector.y * vector.y);

    if (length == 0.f) {
        return {0.f, 0.f};
    }

    return vector / length;
}
// la citirea inputului verific ce tasta e si construiesc directie miscare
void Player::handleInput(float deltaTime) {
    sf::Vector2f movement(0.f, 0.f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        movement.y -= 1.f;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        movement.y += 1.f;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        movement.x -= 1.f;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        movement.x += 1.f;
    }

    movement = normalize(movement);
    sprite.move(movement * speed * deltaTime);
}

void Player::update(float deltaTime) {
    handleInput(deltaTime);
}
// nu lsa playerul afara din fereastra
void Player::keepInsideWindow(unsigned int windowWidth, unsigned int windowHeight) {
    sf::Vector2f position = sprite.getPosition();

    if (position.x < RADIUS) {
        position.x = RADIUS;
    }

    if (position.x > windowWidth - RADIUS) {
        position.x = windowWidth - RADIUS;
    }

    if (position.y < RADIUS) {
        position.y = RADIUS;
    }

    if (position.y > windowHeight - RADIUS) {
        position.y = windowHeight - RADIUS;
    }

    sprite.setPosition(position);
}
//deseneaza playerul in joc
void Player::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}
//setez pozitia playerului la restart
void Player::setPosition(sf::Vector2f position) {
    sprite.setPosition(position);
}

sf::Vector2f Player::getPosition() const {
    return sprite.getPosition();
}

float Player::getRadius() const {
    return RADIUS;
}