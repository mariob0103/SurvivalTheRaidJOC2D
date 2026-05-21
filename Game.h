#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "GameState.h"
#include "Player.h"
#include "Enemy.h"
#include "Bullet.h"
#include "StatisticTracker.h"
class Game {
    // dimensiune fereastra joc
    const unsigned int windowWidth = 1000;
    const unsigned int windowHeight = 700;
    // fereastra principala 
    sf::RenderWindow window;
    Player player;
    // lista gloante si inamici 
    std::vector<Bullet> bullets;
    std::vector<Enemy> enemies;
    //delta time
    sf::Clock clock;
    sf::Font font;
    sf::Text scoreText;//font si text pentru scor
    // timer pentru spawn inamici
    float enemySpawnTimer;
    float enemySpawnInterval;
    // cooldown tragere, planuiesc in viitor un sistem upgrade care sa micsoreze cooldown ul
    float shootCooldown;
    const float shootCooldownMax = 0.18f;

    StatisticTracker<int> score;
    GameState gameState; // stare curenta joc
    
    void processEvents();
    void update(float deltaTime);
    void render();
    // FUNCTII PT MECANICILE JOCULUI
    void handleShooting(float deltaTime);
    void spawnEnemy();
    void updateBullets(float deltaTime);
    void updateEnemies(float deltaTime);
    void checkBulletEnemyCollisions();
    void checkPlayerEnemyCollisions();
    void restart();
    
    sf::Vector2f generateEnemySpawnPosition() const;
    sf::Vector2f normalize(sf::Vector2f vector) const;
    float distanceBetween(sf::Vector2f a, sf::Vector2f b) const;
    void updateWindowTitle();

public:
    Game();// constructor pentru initializare
    void run(); 
};