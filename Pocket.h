#pragma once
#include <SFML/Graphics.hpp>
#include "Vector2.h"

class Pocket {
private:
	sf::Vector2f position;
	float radius;
	sf::CircleShape shape;

public:
	Pocket(sf::Vector2f position, float radius);

	void draw(sf::RenderWindow& window) const;
	bool contains(const sf::Vector2f& point, float objectRadius) const;
};