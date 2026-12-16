#include "Pocket.h"

Pocket::Pocket(sf::Vector2f position, float radius) : position(position), radius(radius) {

    shape.setRadius(radius);
    shape.setOrigin(sf::Vector2f(radius, radius));
    shape.setPosition(position);
    shape.setFillColor(sf::Color::Black);

}

void Pocket::draw(sf::RenderWindow& window) const {

    window.draw(shape);
}

bool Pocket::contains(const sf::Vector2f& point, float objectRadius) const {

    float dx = point.x - position.x;
    float dy = point.y - position.y;

    float distance = dx * dx + dy * dy;
    float capture = radius - objectRadius;

    return capture > 0 && distance < capture * capture;
}