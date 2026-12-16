#pragma once
#include <vector>
#include "Rail.h"
#include "Pocket.h"
#include "Ball.h"
#include "ShotResult.h"

class Table {
private:
    std::vector<Rail> rails;
    std::vector<Pocket> pockets;
    std::vector<Ball> balls;
    float scale;

    ShotResult shotResult;

    bool cueBallPocketed;
    bool shotInProgress;

    void resolveCollision(Ball& first, Ball& second);

public:
    Table(float scale);

    void update(float dt, Ball& cueBall);

    void draw(sf::RenderWindow& window) const;

    void setupBalls(float radius);

    void startShot();

    bool isShotInProgress() const;

    bool allBallStop(const Ball& cueBall) const;

    bool canPlaceCueBall(const sf::Vector2f& position, const Ball& cueBall) const;

    bool placeCueBall(Ball& cueBall, const sf::Vector2f& position);

    ShotResult takeResult();
};