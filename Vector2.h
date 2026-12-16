#pragma once
#include <SFML/System/Vector2.hpp>
#include <cmath>

class Vector2 {
private:
	float x, y;
public:
	Vector2();
	Vector2(float x, float y);

	Vector2 operator+(const Vector2& other) const;
	Vector2 operator-(const Vector2& other) const;
	Vector2 operator*(float scalar) const;

	float getX() const;
	float getY() const;

	float length() const;
	Vector2 normalized() const;

	operator sf::Vector2f() const;
};