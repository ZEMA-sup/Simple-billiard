#pragma once
#include <string>

class Player {
private:
	int score;
	std::string name;

public:
	Player(const std::string name);

	void addScore();
	int getScore() const;
	std::string getName() const;
};