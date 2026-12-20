#include "core/Gameplay.h"
#include <algorithm>

Gameplay::Gameplay(int screenWidth, int screenHeight)
    : screenWidth(screenWidth), screenHeight(screenHeight)
{
}

void Gameplay::reset()
{
    player.reset();
    score.reset();
    obstacles.clear();
    spawnTimer = 0.0f;
    elapsedTime = 0.0f;
    spawnObstacle();
}

Gameplay::UpdateResult Gameplay::update(float dt, bool jumpRequested)
{
    elapsedTime += dt;

    if (jumpRequested)
    {
        player.jump();
    }

    player.update(dt);
    float speed = getObstacleSpeed();

    for (Obstacle& obstacle : obstacles)
    {
        obstacle.update(dt, speed);
    }

    const float spawnInterval = getObstacleSpacing() / speed;
    spawnTimer += dt;

    if (spawnTimer >= spawnInterval)
    {
        spawnObstacle();
        spawnTimer -= spawnInterval;
    }

    obstacles.erase(
        std::remove_if(
            obstacles.begin(),
            obstacles.end(),
            [](const Obstacle& obstacle)
            {
                return obstacle.isOffScreen();
            }
        ),
        obstacles.end()
    );

    if (checkCollision())
    {
        return {true, 0};
    }

    int coinsCollected = 0;
    for (Obstacle& obstacle : obstacles)
    {
        if (obstacle.checkCoinCollision(player.getPosition(), player.getRadius()))
        {
            score.increment(coinPoints);
            ++coinsCollected;
        }
    }

    updateScore();
    return {false, coinsCollected};
}

void Gameplay::spawnObstacle()
{
    float gapHeight = getObstacleGap();

    obstacles.emplace_back(screenWidth, screenHeight, gapHeight);

    if (score.getPoints() >= 10)
    {
        if (GetRandomValue(1, 100) <= 35)
            obstacles.back().spawnCoin();
    }
}

bool Gameplay::checkCollision() const
{
    Vector2 position = player.getPosition();
    float radius = player.getRadius();

    // verifica os limites (em cima e embaixo)
    if (position.y - radius <= 0 || position.y + radius >= screenHeight)
        return true;

    // verifica os obstáculos
    for (const Obstacle& obstacle : obstacles)
    {
        if (obstacle.checkCollision(player))
            return true;
    }

    return false;
}

void Gameplay::updateScore()
{
    for (Obstacle& obstacle : obstacles)
    {
        if (!obstacle.hasPassed() && obstacle.isBehind(player))
        {
            score.increment();
            obstacle.markAsPassed();
        }
    }
}

int Gameplay::getDifficultyLevel() const
{
    return std::min(1 + score.getPoints() / 5, 7);
}

float Gameplay::getObstacleSpeed() const
{
    return 200.0f + (getDifficultyLevel() - 1) * 25.0f;
}

float Gameplay::getObstacleSpacing() const
{
    float initialSpacing = 320.0f;
    float minimumSpacing = 170.f;
    float reductionRate = 2.0f;

    return std::max(minimumSpacing, initialSpacing - reductionRate * elapsedTime);
}

float Gameplay::getObstacleGap() const
{
    float initialGap = 200.0f;
    float minimumGap = 130.0f;
    float reductionRate = 1.0f;

    return std::max(minimumGap, initialGap - reductionRate * elapsedTime);
}
const Player& Gameplay::getPlayer() const
{
    return player;
}

const std::vector<Obstacle>& Gameplay::getObstacles() const
{
    return obstacles;
}

const Score& Gameplay::getScore() const
{
    return score;
}
