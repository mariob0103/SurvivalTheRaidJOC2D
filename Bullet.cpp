#include "Bullet.h"
// constructorul primeste pozitia de start si directia in ca merge glont
// aaici setez forma glontului culoarea pozitia si viteza lui
Bullet::Bullet(sf::Vector2f position, sf::Vector2f direction) {
    shape.setRadius(RADIUS);
    shape.setOrigin({RADIUS, RADIUS});
    shape.setFillColor(sf::Color::Yellow);
    shape.setPosition(position);
    velocity = direction * SPEED; //viteza glont
}
// la fiecare miscare glontul se deplaseaza in directia calculata
// tinand cont de deltaTime ca miscarea sa fie constanta
void Bullet::update(float deltaTime) {
    shape.move(velocity * deltaTime);
}

// deseneaza glontul 
void Bullet::draw(sf::RenderWindow& window) const {
    window.draw(shape);
}
// F imp! verific daca glontul a iesit din ecran
// ca sa il scot din vector gloante in cazul in care a iesit
bool Bullet::isOffScreen(unsigned int windowWidth, unsigned int windowHeight) const {
    sf::Vector2f pos = shape.getPosition(); 

    return pos.x < 0 || pos.x > windowWidth ||
           pos.y < 0 || pos.y > windowHeight;
}

sf::Vector2f Bullet::getPosition() const {
    return shape.getPosition(); // eturneaza pozitia glontului
}
// returneaza raza glontului ca sa vad daca a lovit enemy
float Bullet::getRadius() const {
    return RADIUS;
}