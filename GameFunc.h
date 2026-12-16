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

int showMainMenu() {
    int choice;

    while (true) {
        std::cout << "\n========== RUSSIAN BILLIARD ==========\n";
        std::cout << "1. New game\n";
        std::cout << "2. Exit\n";
        std::cout << "======================================\n";

        std::cout << "Choose action: ";

        if (std::cin >> choice && (choice == 1 || choice == 2)) {
            return choice;
        }

        std::cout << "Invalid choice. Try again.\n";

        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

void showGameInfo(const Game& game) {
    std::cout << "\n========== GAME INFO ==========\n";

    std::cout << "Current player: "
        << game.getCurrentPlayer().getName() << '\n';

    std::cout << game.getPlayer(0).getName()
        << ": " << game.getPlayer(0).getScore() << '\n';

    std::cout << game.getPlayer(1).getName()
        << ": " << game.getPlayer(1).getScore() << '\n';

    std::cout << "===============================\n";
}


void runGame(const std::string& firstPlayer,
    const std::string& secondPlayer) {

    sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();

    float screenWidth = static_cast<float>(desktopMode.size.x);
    float screenHeight = static_cast<float>(desktopMode.size.y);
    float scaleX = screenWidth / 1920.0f;
    float scaleY = screenHeight / 1080.0f;

    float shotSpeed = 1000.0f;
    const float minShotSpeed = 100.0f;
    const float maxShotSpeed = 4000.0f;
    const float speedStep = 100.0f;

    float scale = std::min(scaleX, scaleY);

    float ballRadius = 22.0f * scale;

    bool cueBallPlaceMode = false;




    // Создание окна
    sf::RenderWindow window(desktopMode, "Russian Billiard 2D", sf::State::Fullscreen);
    window.setFramerateLimit(60);

    sf::Vector2f cueBallStartPosition(1440.0f * scale, 540.0f * scale);

    Ball cueBall(cueBallStartPosition.x, cueBallStartPosition.y, ballRadius, sf::Color::Yellow);


    Table table(scale);
    table.setupBalls(ballRadius);

    Game game(firstPlayer, secondPlayer);

    sf::RectangleShape barBackground;       //полоса идикатор силы 
    sf::RectangleShape barFill;


    barBackground.setPosition({ 150.0f * scale, 1060.0f * scale });
    barFill.setPosition({ 150.0f * scale, 1060.0f * scale });

    barBackground.setSize({ 600.0f * scale, 15.0f * scale });
    barBackground.setFillColor(sf::Color(70, 70, 70));

    barFill.setFillColor(sf::Color::Yellow);


    sf::CircleShape player1Light(15.0f * scale);            //индикатор активного игрока
    sf::CircleShape player2Light(15.0f * scale);

    player1Light.setPosition({ 770.0f * scale, 1045.0f * scale });
    player2Light.setPosition({ 870.0f * scale, 1045.0f * scale });

    player1Light.setFillColor(sf::Color::Green);
    player2Light.setFillColor(sf::Color(70, 70, 70));

    while (window.isOpen()) {

        // Обработка событий SFML 3.1.0
        while (const std::optional event = window.pollEvent())
        {
            // Закрытие окна
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Нажатие клавиши удара
            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {

                    if (cueBallPlaceMode) {

                        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
                        sf::Vector2f mouseWorld = window.mapPixelToCoords(mousePixel);

                        if (table.placeCueBall(cueBall, mouseWorld)) {
                            cueBallPlaceMode = false;
                        }
                    }

                    else if (!table.isShotInProgress() && table.allBallStop(cueBall) && cueBall.isActive() && !game.gameIsOver()) {

                        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
                        sf::Vector2f mouseWorld = window.mapPixelToCoords(mousePixel);

                        table.startShot();
                        cueBall.shootTowards(mouseWorld, shotSpeed);
                    }
                }
            }

            if (const auto& keyPressed = event->getIf<sf::Event::KeyPressed>()) {       //изменение силы
                if (keyPressed->code == sf::Keyboard::Key::Right) {
                    shotSpeed = std::min(shotSpeed + speedStep, maxShotSpeed);
                }
                if (keyPressed->code == sf::Keyboard::Key::Left) {
                    shotSpeed = std::max(shotSpeed - speedStep, minShotSpeed);
                }
            }

        }

        float dt = 1.0f / 120.0f;           //количество проверок физики в секунду

        table.update(dt, cueBall);

        if (table.isShotInProgress() && table.allBallStop(cueBall)) {
            ShotResult result = table.takeResult();

            game.processShot(result.pocketedBalls, result.cueBallPocketed);

            showGameInfo(game);

            if (result.cueBallPocketed && !game.gameIsOver()) {
                if (table.canPlaceCueBall(cueBallStartPosition, cueBall)) {
                    table.placeCueBall(cueBall, cueBallStartPosition);
                }
                else {
                    cueBallPlaceMode = true;
                }
            }

        }

        if (game.gameIsOver()) {
            std::cout << "\n========== GAME OVER ==========\n";
            std::cout << "Winner: "
                << game.getWinner().getName() << '\n';
            std::cout << "===============================\n";

            break;
        }

        if (game.getCurrentPlayerIndex() == 0) {                //смена цвета индикатора игрока
            player1Light.setFillColor(sf::Color::Green);
            player2Light.setFillColor(sf::Color(70, 70, 70));
        }
        else {
            player1Light.setFillColor(sf::Color(70, 70, 70));
            player2Light.setFillColor(sf::Color::Green);
        }

        float powerPercent = (shotSpeed - minShotSpeed) / (maxShotSpeed - minShotSpeed);  //изменение индикатора силы

        barFill.setSize({ 600.0f * scale * powerPercent,15.0f * scale });

        // отрисовка
        window.clear(sf::Color(34, 139, 34));

        if (cueBall.isActive() && !table.isShotInProgress()) {                  //прицельная полоса
            sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
            sf::Vector2f mouseWorld = window.mapPixelToCoords(mousePixel);

            cueBall.drawAim(window, mouseWorld);
        }

        table.draw(window);
        cueBall.draw(window);

        window.draw(player1Light);
        window.draw(player2Light);

        window.draw(barBackground);
        window.draw(barFill);

        window.display();
    }
}

void startNewGame() {
    std::string firstPlayer;
    std::string secondPlayer;

    std::cout << "\nEnter first player's name: ";
    std::cin >> firstPlayer;

    std::cout << "Enter second player's name: ";
    std::cin >> secondPlayer;

    runGame(firstPlayer, secondPlayer);
}