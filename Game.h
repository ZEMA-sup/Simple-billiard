#pragma once
#include <array>
#include <string>
#include "Player.h"

class Game {
private:
	std::array<Player, 2> players;
	const int winScore = 8;
	int currentPlayer;
	bool gameOver;

public:
	Game(const std::string& firstPlayerName,
		const std::string& secondPlayerName);

	int getCurrentPlayerIndex() const;

	void processShot(int pocketedBalls, bool cueBallPocketed);
	void nextTurn();
	void checkWinner();

	Player& getCurrentPlayer();
	const Player& getCurrentPlayer() const;

	const Player& getPlayer(int index) const;
	const Player& getWinner() const;

	bool gameIsOver() const;
};