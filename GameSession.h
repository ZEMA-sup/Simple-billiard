#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <optional>
#include <algorithm>
#include <iostream>
#include "Ball.h"
#include "Table.h"
#include "Game.h"

int showMainMenu();
void showGameInfo(const Game& game);
void runGame(const std::string& firstPlayer, const std::string& secondPlayer);
void startNewGame();
