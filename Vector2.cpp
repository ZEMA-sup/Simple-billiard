#include <SFML/System/Vector2.hpp>
#include "Vector2.h"

Vector2::Vector2() : x(0), y(0) {}
Vector2::Vector2(float x, float y) : x(x), y(y) {}

Vector2 Vector2::operator+(const Vector2& other) const {
	return Vector2(x + other.x, y + other.y);
}

Vector2 Vector2::operator-(const Vector2& other) const {
	return Vector2(x - other.x, y - other.y);
}

Vector2 Vector2::operator*(float scalar) const {
	return Vector2(x * scalar, y * scalar);
}

Vector2::operator sf::Vector2f() const {
	return sf::Vector2f(x, y);
}

float Vector2::getX() const {
	return x;
}

float Vector2::getY() const {
	return y;
}

float Vector2::length() const {
	return std::sqrt(x * x + y * y);
}

Vector2 Vector2::normalized() const {
	float len = length();
	if (len == 0) {
		return Vector2(0, 0);
	}
	return Vector2(x / len, y / len);
}
