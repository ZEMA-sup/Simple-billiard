#include <SFML/Graphics.hpp>
#include "Ball.h"
#include "Vector2.h"

Ball::Ball(float x, float y, float r, sf::Color color): position(x, y), velocity(0.0f,0.0f), radius(r), active(true) {

    shape.setRadius(r);
    shape.setFillColor(color);
    shape.setOrigin(sf::Vector2f(r, r)); // Центр круга совпадает с координатами позиции
    shape.setPosition(sf::Vector2f(x, y));
}

// Обновление состояния
void Ball::update(float dt) {
    

    // трение
    const float friction = 30.0f;
    const float g = 9.81f;

    float speed = velocity.length();
    float stopping = friction * g * dt;

    // порог остановки
    if (speed <= stopping || speed <= 5.0f) {
        velocity = Vector2(0.0f, 0.0f);
    }
    else {
        velocity = velocity - velocity.normalized() * stopping;
    }

    position = position + velocity * dt;

    // Синхронизация графики с логикой
    shape.setPosition(position);
}

sf::Vector2f Ball::getPosition() const {
    return position;
}

float Ball::getRadius() const {
    return radius;
}

float Ball::getSpeed() const {
    return velocity.length();
}

sf::Vector2f Ball::getVelocity() const {
    return velocity;
}

void Ball::setVelocity(const sf::Vector2f& newVelocity) {
    velocity = newVelocity;
}

void Ball::draw(sf::RenderWindow& window) const {
    if (!active) {
        return;
    }
    window.draw(shape);
}

void Ball::stop() {
    velocity = sf::Vector2f(0.0f, 0.0f);
}


void Ball::shootTowards(const sf::Vector2f& target, float speed) {

    sf::Vector2f direction = position - target;

    if (direction.length() == 0.0f) {
        return;
    }

    direction = direction.normalized();

    velocity = direction * speed;
}

void Ball::setPosition(const sf::Vector2f& newPosition) {
    position = newPosition;
    shape.setPosition(newPosition);
}

void Ball::setActive(bool value) {
    active = value;
}

bool Ball::isActive() const {
    return active;
}

void Ball::drawAim(sf::RenderWindow& window, const sf::Vector2f& target) const {
    
    if (!active) {
        return;
    }

    sf::Vector2f direction(position.x - target.x, position.y - target.y);

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length == 0.0f) {
        return;
    }

    direction.x /= length;
    direction.y /= length;

    sf::Vertex line[] = { { position, sf::Color::White }, { position + direction * 500.0f, sf::Color::White }};
    window.draw(line, 2, sf::PrimitiveType::Lines);
}
