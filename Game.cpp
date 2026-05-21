#include "Game.h"
#include "EnemyFactory.h"
#include <stdexcept>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <sstream>
#include <optional>

Game::Game()
    : window(sf::VideoMode({1000, 700}), "Survival Shooter"),
      player({500.f, 350.f}, "assets/player.png"),
      scoreText(font),
      enemySpawnTimer(0.f),
      enemySpawnInterval(1.2f),
      shootCooldown(0.f),
      score(),
      gameState()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    window.setFramerateLimit(60);
    //incarc fontul din assets arial.ttf pt SCOR
    if (!font.openFromFile("assets/arial.ttf")) {
        throw std::runtime_error("Nu s-a putut incarca fontul assets/arial.ttf");
    }

    scoreText.setCharacterSize(26);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({15.f, 10.f});
}

void Game::run() {
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();

        processEvents();

        if (gameState.isPlaying()) {
            update(deltaTime);
        }

        updateWindowTitle();
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (gameState.isGameOver()) {
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::R) {
                    restart(); // daca e game over apas R pentru restart
                }
            }
        }
    }
}
//actualizeaza toate elementele jocului
void Game::update(float deltaTime) {
    player.update(deltaTime);
    player.keepInsideWindow(windowWidth, windowHeight);

    handleShooting(deltaTime);

    enemySpawnTimer += deltaTime;

    if (enemySpawnTimer >= enemySpawnInterval) {
        spawnEnemy();
        enemySpawnTimer = 0.f;
        // la un anumit interval apare alt inamic
        // acest interval scade ca sa devina jocul mai greu
        if (enemySpawnInterval > 0.35f) {
            enemySpawnInterval -= 0.015f;
        }
    }

    updateBullets(deltaTime);
    updateEnemies(deltaTime);

    checkBulletEnemyCollisions();
    checkPlayerEnemyCollisions();
}
// pentru desenarea obiectelor de pe ecran
void Game::render() {
    window.clear(sf::Color(25, 25, 25));

    scoreText.setString("Scor: " + std::to_string(score.getCurrentValue()));

    for (const auto& bullet : bullets) {
        bullet.draw(window);
    }

    for (const auto& enemy : enemies) {
        enemy.draw(window);
    }

    player.draw(window);

    window.draw(scoreText);

    window.display();
}
//pentru tragerea cu ajutorulul directiei mouseului
void Game::handleShooting(float deltaTime) {
    shootCooldown -= deltaTime;

    if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && shootCooldown <= 0.f) {
        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        sf::Vector2f mouseWorld = window.mapPixelToCoords(mousePixel);

        sf::Vector2f direction = mouseWorld - player.getPosition();
        direction = normalize(direction);

        if (direction.x != 0.f || direction.y != 0.f) {
            bullets.push_back(Bullet(player.getPosition(), direction));
            shootCooldown = shootCooldownMax;
        }
    }
}
//creeaza inamic nou folosind enemyfactory
void Game::spawnEnemy() {
    enemies.push_back(
        EnemyFactory::createRandomEnemy(generateEnemySpawnPosition())
    );
}
// actualieaza glonantele 
void Game::updateBullets(float deltaTime) {
    for (auto& bullet : bullets) {
        bullet.update(deltaTime);
    }

    for (int i = static_cast<int>(bullets.size()) - 1; i >= 0; i--) {
        if (bullets[i].isOffScreen(windowWidth, windowHeight)) {
            bullets.erase(bullets.begin() + i); // sterge gloantele ce ies din ecran
        }
    }
}

void Game::updateEnemies(float deltaTime) {
    for (auto& enemy : enemies) {
        enemy.setTargetPosition(player.getPosition());//actualizeaza fiecare inamic ca sa urmareasca playerul
        enemy.update(deltaTime);
    }
}

void Game::checkBulletEnemyCollisions() {
    for (int i = static_cast<int>(bullets.size()) - 1; i >= 0; i--) {
        bool bulletDestroyed = false;

        for (int j = static_cast<int>(enemies.size()) - 1; j >= 0; j--) {
            float distance = distanceBetween(
                bullets[i].getPosition(),
                enemies[j].getPosition()
            );
            if (distance < bullets[i].getRadius() + enemies[j].getRadius()) {
                enemies[j].takeDamage(1); //verifica daca gloantele lovesc enemy

                bullets.erase(bullets.begin() + i);
                bulletDestroyed = true;

    if (enemies[j].isDead()) {
        score.add(enemies[j].getScoreValue());// daca inamicul moare adauga puncte
        enemies.erase(enemies.begin() + j); // sterge inamic din vector
       
    }

    break;
}
        }

        if (bulletDestroyed) {
            continue;
        }
    }
}

void Game::checkPlayerEnemyCollisions() {
    for (const auto& enemy : enemies) {
        float distance = distanceBetween(
            player.getPosition(),
            enemy.getPosition()
        );

        if (distance < player.getRadius() + enemy.getRadius()) {
            gameState.setGameOver(); // verifica daca un inamic atinge playerul
            // in caz ca da OPRESTE JOCUL
            break;
        }
    }
}
// folosit pentru a reseta jocul la apasarea tastei r
void Game::restart() {
    player.setPosition({windowWidth / 2.f, windowHeight / 2.f});
    bullets.clear(); // da resest la gloante la inamici
    enemies.clear();

    score.reset(); // da reset la scor
    enemySpawnTimer = 0.f;
    enemySpawnInterval = 1.2f;
    shootCooldown = 0.f;
    gameState.setPlaying();
}
// folosit pentru a genera o pozitie de spawn random pe una dintre marginile ecranului
sf::Vector2f Game::generateEnemySpawnPosition() const {
    int side = std::rand() % 4;

    float x = 0.f;
    float y = 0.f;

    if (side == 0) {
        x = static_cast<float>(std::rand() % windowWidth);
        y = -18.f;
    } else if (side == 1) {
        x = static_cast<float>(std::rand() % windowWidth);
        y = windowHeight + 18.f;
    } else if (side == 2) {
        x = -18.f;
        y = static_cast<float>(std::rand() % windowHeight);
    } else {
        x = windowWidth + 18.f;
        y = static_cast<float>(std::rand() % windowHeight);
    }

    return {x, y};
}
// normalizarea unui vector pentru a avea doar directia lui
sf::Vector2f Game::normalize(sf::Vector2f vector) const {
    float length = std::sqrt(vector.x * vector.x + vector.y * vector.y);

    if (length == 0.f) {
        return {0.f, 0.f};
    }

    return vector / length;
}

float Game::distanceBetween(sf::Vector2f a, sf::Vector2f b) const {
    float dx = a.x - b.x; 
    float dy = a.y - b.y; 

    return std::sqrt(dx * dx + dy * dy); // calculeaza distanta dintre 2 puncte
}

void Game::updateWindowTitle() {
    std::stringstream title;
 // folosit pt a actualiza titlul cu highest score si numele jocului respectiv game over
    if (gameState.isPlaying()) {
        title << "Survive The Raid | Score: " << score.getCurrentValue() << " | Best: " << score.getHighestValue();
    } else {
        title << "GAME OVER | Score: " << score.getCurrentValue() << " | Best: " << score.getHighestValue() << " | Apasa R pentru restart";
    }

    window.setTitle(title.str());
}