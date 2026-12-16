#include <algorithm>
#include <cmath>
#include "Table.h"

Table::Table(float scale): scale(scale) , cueBallPocketed(false), shotInProgress(false){
	Rail leftRail, rightRail, upLeftRail, upRightRail, DownLeftRail, DownRightRail;

	leftRail.addShape({ { 0.0f *scale ,50.0f * scale }, { 40.0f * scale,80.0f * scale }, { 40.0f * scale,1000.0f * scale}, { 0.0f * scale,1030.0f * scale } });
	
	rails.push_back(leftRail);

	rightRail.addShape({ { 1880.0f * scale,80.0f * scale}, { 1920.0f * scale,50.0f * scale }, { 1920.0f * scale,1030.0f * scale }, { 1880.0f * scale,1000.0f * scale } });
	
	rails.push_back(rightRail);

	upLeftRail.addShape({{50.0f * scale, 0.0f * scale},{930.0f * scale,0.0f * scale},{930.0f * scale,40.0f * scale},{80.0f * scale, 40.0f * scale} });
	upRightRail.addShape({{990.0f * scale, 0.0f * scale},{1870.0f * scale,0.0f * scale},{1840.0f * scale,40.0f * scale},{990.0f * scale, 40.0f * scale} });
	
	rails.push_back(upLeftRail);
	rails.push_back(upRightRail);

	DownLeftRail.addShape({ {80.0f * scale, 1040.0f * scale},{930.0f * scale,1040.0f * scale},{930.0f * scale,1080.0f * scale},{50.0f * scale, 1080.0f * scale} });
	DownRightRail.addShape({ {990.0f * scale, 1040.0f * scale},{1840.0f * scale,1040.0f * scale},{1870.0f * scale,1080.0f * scale},{990.0f * scale, 1080.0f * scale} });
	
	rails.push_back(DownLeftRail);
	rails.push_back(DownRightRail);



	pockets.emplace_back(sf::Vector2f(20.0f*scale, 20.0f*scale), 40.0f*scale);
	pockets.emplace_back(sf::Vector2f(960.0f * scale, 5.0f * scale), 35.0f * scale);
	pockets.emplace_back(sf::Vector2f(1900.0f * scale, 20.0f * scale), 40.0f * scale);

	pockets.emplace_back(sf::Vector2f(20.0f * scale, 1060.0f * scale), 40.0f * scale);
	pockets.emplace_back(sf::Vector2f(960.0f * scale, 1075.0f * scale), 35.0f * scale);
	pockets.emplace_back(sf::Vector2f(1900.0f * scale, 1060.0f * scale), 40.0f * scale);

}

void Table::update(float dt, Ball& cueBall) {

	for (auto& ball : balls) {
		ball.update(dt);
	}

	if (!cueBallPocketed) {
		cueBall.update(dt);
	}

	//проверка столкновения шар-шар и шар-биток
	for (int iteration = 0; iteration < 4; iteration++) {
		for (size_t i = 0; i < balls.size(); i++) {
			for (size_t j = i + 1; j < balls.size(); j++) {
				resolveCollision(balls[i], balls[j]);
			}
		}

		if (cueBall.isActive()) {
			for (auto& ball : balls) {
				resolveCollision(ball, cueBall);
			}
		}
	}

	const float restKoef = 0.75f;

	// Столкновения объектных шаров с бортиками
	for (auto& ball : balls) {
		for (const auto& rail : rails) {
			rail.resolveCollision(ball, restKoef);
		}
	}

	// Столкновение битка с бортиками
	if (!cueBallPocketed) {
		for (const auto& rail : rails) {
			rail.resolveCollision(cueBall, restKoef);
		}
	}


	for (auto it = balls.begin(); it != balls.end();) {
		bool pocketed = false;

		for (const auto& pocket : pockets) {
			if (pocket.contains(it->getPosition(), it->getRadius())) {
				pocketed = true;
				break;
			}
		}

		if (pocketed) {
			shotResult.pocketedBalls++;
			it = balls.erase(it);
		}
		else {
			++it;
		}
	}

	if (!cueBallPocketed) {
		for (const auto& pocket : pockets) {
			if (pocket.contains(cueBall.getPosition(), cueBall.getRadius())) {
				shotResult.cueBallPocketed = true;
				cueBallPocketed = true;
				cueBall.setActive(false);
				cueBall.stop();
				break;
			}
		}
	}


}

void Table::draw(sf::RenderWindow& window) const {
	for (const auto& rail : rails) {
		rail.draw(window);
	}
	for (const auto& pocket : pockets)
	{
		pocket.draw(window);
	}
	for (const auto& ball : balls) {
		ball.draw(window);
	}
}

void Table::setupBalls(float radius) {
	balls.clear();

	const float startX = 480.0f * scale;
	const float startY = 540.0f * scale;

	const float horizontSpacing = std::sqrt(3.0f) * radius;
	const float verticalSpacing = 2.0f * radius;

	for (int row = 0; row < 5; row++) {
		for (int column = 0; column <= row; column++) {

			float x = startX - row * horizontSpacing;

			float y = startY - (column - row / 2.0f) * verticalSpacing;

			balls.emplace_back(x, y, radius, sf::Color::White);
		}
	}

}

void Table::startShot() {
	shotResult = ShotResult{};
	shotInProgress = true;
}

bool Table::isShotInProgress() const {
	return shotInProgress;
}

bool Table::allBallStop(const Ball& cueBall) const {
	const float stopSpeed = 5.0f;

	if (cueBall.getSpeed() > stopSpeed) {
		return false;
	}

	for (const auto& ball : balls) {
		if (ball.getSpeed() > stopSpeed) {
			return false;
		}
	}

	return true;
}

bool Table::canPlaceCueBall(const sf::Vector2f& position, const Ball& cueBall) const {
	const float radius = cueBall.getRadius();

	for (const auto& pocket : pockets) {
		if (pocket.contains(position, radius)) {
			return false;
		}
	}

	for (const auto& ball : balls) {
		float dx = position.x - ball.getPosition().x;
		float dy = position.y - ball.getPosition().y;

		float minDistance = radius + ball.getRadius();

		if (dx * dx + dy * dy < minDistance * minDistance) {
			return false;
		}
	}

	return true;
}

bool Table::placeCueBall(Ball& cueBall, const sf::Vector2f& position) {
	if (!canPlaceCueBall(position, cueBall)) {
		return false;
	}

	cueBall.stop();
	cueBall.setPosition(position);
	cueBall.setActive(true);

	cueBallPocketed = false;

	return true;
}

ShotResult Table::takeResult() {
	ShotResult result = shotResult;

	shotResult = ShotResult{};
	shotInProgress = false;

	return result;
}

void Table::resolveCollision(Ball& first, Ball& second) {

	sf::Vector2f pos1 = first.getPosition();
	sf::Vector2f pos2 = second.getPosition();

	sf::Vector2f delta(pos2.x - pos1.x, pos2.y - pos1.y);

	float distance2 = delta.x * delta.x + delta.y * delta.y;
	float minDistance = first.getRadius() + second.getRadius();

	if (distance2 > minDistance * minDistance) {
		return;
	}

	float distance = std::sqrt(distance2);

	if (distance == 0.0f) {
		return;
	}

	sf::Vector2f normal(delta.x / distance, delta.y / distance);

	float overlap = minDistance - distance;

	pos1.x -= normal.x * overlap * 0.5f;
	pos1.y -= normal.y * overlap * 0.5f;

	pos2.x += normal.x * overlap * 0.5f;
	pos2.y += normal.y * overlap * 0.5f;

	first.setPosition(pos1);
	second.setPosition(pos2);

	sf::Vector2f velocity1 = first.getVelocity();
	sf::Vector2f velocity2 = second.getVelocity();

	sf::Vector2f relativeVelocity(velocity2.x - velocity1.x, velocity2.y - velocity1.y);

	float velocityAlongNormal = relativeVelocity.x * normal.x + relativeVelocity.y * normal.y;

	if (velocityAlongNormal >= 0.0f) {
		return;
	}

	const float restitution = 0.95f;

	float impulseMagnitude = -(1.0f + restitution) * velocityAlongNormal / 2.0f;

	sf::Vector2f impulse(normal.x * impulseMagnitude, normal.y * impulseMagnitude);

	velocity1.x -= impulse.x;
	velocity1.y -= impulse.y;

	velocity2.x += impulse.x;
	velocity2.y += impulse.y;

	first.setVelocity(velocity1);
	second.setVelocity(velocity2);
}
