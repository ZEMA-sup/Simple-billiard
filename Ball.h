#pragma once
#include <SFML/Graphics.hpp>
#include "Vector2.h"

class Ball {
private:
sf::Vector2f position;
sf::Vector2f velocity;

	float radius;

	sf::CircleShape shape;

	bool active;

public:
	Ball(float x, float y,float r, sf::Color color);

	void update(float dt);
	void draw(sf::RenderWindow& window) const;

	sf::Vector2f getPosition() const;

	float getRadius() const;
	float getSpeed() const;

	sf::Vector2f getVelocity() const;

	void setVelocity(const sf::Vector2f& newVelocity);
	void setPosition(const sf::Vector2f & newPosition);
	void setActive(bool value);

	bool isActive() const;

	void stop();
	void shootTowards(const sf::Vector2f& target, float speed);
	void drawAim(sf::RenderWindow& window, const sf::Vector2f& target) const;
};
