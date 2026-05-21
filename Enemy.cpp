#include "Enemy.h"
#include <cmath>
#include <stdexcept>
// am constructor cu pozitie, viteza, raza, viata, punctaj,textura

Enemy::Enemy(
    sf::Vector2f position,
    float enemyRadius,
    float enemySpeed,
    const std::string& texturePath,
    int enemyHealth,
    int enemyScoreValue
)
    : texture(std::make_shared<sf::Texture>()),
      sprite(*texture),
      speed(enemySpeed),
      radius(enemyRadius),
      health(enemyHealth, 0, enemyHealth),
      scoreValue(enemyScoreValue),
      targetPosition(position)
{
    // textura enemy in cazul in care nu merge este eroare cu throw
    if (!texture->loadFromFile(texturePath)) {
        throw std::runtime_error("Nu s-a putut incarca textura inamicului: " + texturePath);
    }
    // textura setata pt sprite
    sprite.setTexture(*texture, true);

    sf::Vector2u textureSize = texture->getSize();

    sprite.setTextureRect(sf::IntRect(
        {0, 0},
        {static_cast<int>(textureSize.x), static_cast<int>(textureSize.y)}
    ));
    // pun originea in centru ca poz si coliziunile sa fie mai usor de calculat
    sprite.setOrigin({
        textureSize.x / 2.f,
        textureSize.y / 2.f
    });
    // scalez imaginea in functie de raza INAMIC ex: cel rapid e mai mic TANK e MAREEE
    float drawSize = radius * 3.f;

    sprite.setScale({
        drawSize / static_cast<float>(textureSize.x),
        drawSize / static_cast<float>(textureSize.y)
    });

    sprite.setPosition(position);
}
// pozitie tinta inamic adica player
void Enemy::setTargetPosition(sf::Vector2f target) {
    targetPosition = target;
}
// actualizez pozitie inamic
// inamicul calculeaza directia catre player si vine spre el
void Enemy::update(float deltaTime) {
    sf::Vector2f position = sprite.getPosition();
    sf::Vector2f direction = targetPosition - position;

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length != 0.f) {
        direction /= length;
    }

    sprite.move(direction * speed * deltaTime);
}
// deseneaza inamicul
void Enemy::draw(sf::RenderWindow& window) const {
    window.draw(sprite);
}
// returneaza pozitie inamic
sf::Vector2f Enemy::getPosition() const {
    return sprite.getPosition();
}

float Enemy::getRadius() const {
    return radius;
}
// scade din viata daca e lovit
void Enemy::takeDamage(int damage) {
    health.decrease(damage);
}
// verifica daca inamicul are 0 viata
bool Enemy::isDead() const {
    return health.isAtMinimum();
}
// player ul este punctat pt ce tip inamic a omorat
int Enemy::getScoreValue() const {
    return scoreValue;
}