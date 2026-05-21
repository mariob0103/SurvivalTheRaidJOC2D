#pragma once

#include "Enemy.h"
#include <SFML/Graphics.hpp>

class EnemyFactory {
    static constexpr int BASIC_CHANCE = 60;
    static constexpr int FAST_CHANCE = 85;
    static constexpr int MAX_RANDOM_VALUE = 100;
public:
// toate tipurile de inamici din joc
    enum class EnemyType {
        Basic,
        Fast,
        Tank
    };

    static Enemy createEnemy(EnemyType type, sf::Vector2f position);
    static Enemy createRandomEnemy(sf::Vector2f position);

};