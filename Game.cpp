#include "Game.h"

Game::Game(const std::string& firstPlayerName, const std::string& secondPlayerName): players{Player(firstPlayerName), Player(secondPlayerName)},currentPlayer(0), gameOver(false) {

}

int Game::getCurrentPlayerIndex() const {
	return currentPlayer;
}

void Game::nextTurn() {
	currentPlayer = (currentPlayer + 1) % 2;
}

Player& Game::getCurrentPlayer() {
	return players[currentPlayer];
}

const Player& Game::getCurrentPlayer() const {
	return players[currentPlayer];
}

const Player& Game::getPlayer(int index) const {
	return players.at(index);
}

bool Game::gameIsOver() const {
	return gameOver;
}

void Game::checkWinner() {
	for (const auto& player : players) {
		if (player.getScore() >= winScore) {
			gameOver = true;
			return;
		}
	}
}

void Game::processShot(int pocketedBalls, bool cueBallPocketed) {
	if (gameOver) {
		return;
	}

	Player& player = getCurrentPlayer();

	for (int i = 0; i < pocketedBalls; i++) {
		player.addScore();
	}

	checkWinner();

	if (gameOver) {
		return;
	}

	if (cueBallPocketed || pocketedBalls == 0) {
		nextTurn();
	}

}

const Player& Game::getWinner() const {
	for (const auto& player : players) {
		if (player.getScore() >= winScore) {
			return player;
		}
	}
	return players[0];
}