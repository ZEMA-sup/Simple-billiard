#include <cmath>
#include <limits>
#include <algorithm>
#include "Rail.h"

void Rail::addShape(const std::vector<sf::Vector2f>& vertices) {

	sf::ConvexShape shape;

	shape.setPointCount(vertices.size());

	for (std::size_t i = 0; i < vertices.size(); ++i) {
		shape.setPoint(i, vertices[i]);
	}

	shape.setFillColor(sf::Color(100, 60, 30));

	shapes.push_back(shape);

}

void Rail::draw(sf::RenderWindow& window) const {

	for (const auto& shape : shapes) {
		window.draw(shape);
	}
}

void Rail::resolveCollision(Ball& ball, float restitution) const {

	for (const auto& shape : shapes) {

		sf::Vector2f center = ball.getPosition();
		float radius = ball.getRadius();

		sf::Vector2f closestPoint;
		float minDistance2 = std::numeric_limits<float>::max();

		bool hasPos = false;
		bool hasNeg = false;

		for (std::size_t i = 0; i < shape.getPointCount(); i++) {

			sf::Vector2f a = shape.getTransform().transformPoint(shape.getPoint(i));
			sf::Vector2f b = shape.getTransform().transformPoint(shape.getPoint((i + 1) % shape.getPointCount()));

			sf::Vector2f edge(b.x - a.x, b.y - a.y);

			float cross = edge.x * (center.y - a.y) - edge.y * (center.x - a.x);

			if (cross > 0.0001f) hasPos = true;
			if (cross < -0.0001f) hasNeg = true;

			float edgeLength2 = edge.x * edge.x + edge.y * edge.y;

			if (edgeLength2 == 0.0f) continue;

			float t = ((center.x - a.x) * edge.x + (center.y - a.y) * edge.y) / edgeLength2;

			t = std::clamp(t, 0.0f, 1.0f);

			sf::Vector2f point(a.x + t * edge.x, a.y + t * edge.y);

			float dx = center.x - point.x;
			float dy = center.y - point.y;

			float distance2 = dx * dx + dy * dy;

			if (distance2 < minDistance2) {
				minDistance2 = distance2;
				closestPoint = point;
			}
		}

		bool inside = !(hasPos && hasNeg);

		float distance = std::sqrt(minDistance2);

		if (!inside && distance >= radius) {
			continue;
		}

		if (distance < 0.0001f) {
			continue;
		}

		sf::Vector2f normal;

		float correction;

		if (inside) {
			normal = sf::Vector2f((closestPoint.x - center.x) / distance, (closestPoint.y - center.y) / distance);

			correction = radius + distance;
		}
		else {
			normal = sf::Vector2f((center.x - closestPoint.x) / distance, (center.y - closestPoint.y) / distance);

			correction = radius - distance;
		}

		center.x += normal.x * correction;
		center.y += normal.y * correction;

		ball.setPosition(center);

		sf::Vector2f velocity = ball.getVelocity();

		float velocityAlongNormal = velocity.x * normal.x + velocity.y * normal.y;

		if (velocityAlongNormal < 0.0f) {

			velocity.x -= (1.0f + restitution) * velocityAlongNormal * normal.x;
			velocity.y -= (1.0f + restitution) * velocityAlongNormal * normal.y;

			ball.setVelocity(velocity);
		}
	}
}
