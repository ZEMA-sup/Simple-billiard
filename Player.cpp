#include "Player.h"

Player::Player(const std::string name): name(name), score(0) {

}

void Player::addScore() {
	score += 1;
}

int Player::getScore() const {
	return score;
}

std::string Player::getName() const {
	return name;
}