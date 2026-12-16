#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Vector2.h"
#include "Ball.h"

class Rail {
private:
	std::vector<sf::ConvexShape> shapes;

public:
	void addShape(const std::vector<sf::Vector2f>& vertices);
	void draw(sf::RenderWindow& window) const;

	void resolveCollision(Ball& ball, float restitution) const;
};