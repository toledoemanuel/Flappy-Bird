#include "Coin.h"
#include <cmath>

Coin::Coin(float x, float y)
{
    position = {x,y};

    baseY = y;
    radius = 15.0f;

    animationTimer = 0.0f;
    amplitude = 12.0f;
    frequency = 1.5f;

    collected = false;
}

void Coin::update(float dt, float x)
{
    if (collected)
        return;
    
    animationTimer += dt;

    position.x = x;

    position.y = baseY + amplitude * std::sin(2.0f * PI * frequency * animationTimer);
}

void Coin::draw() const
{
    if (collected)
        return;
    
    DrawCircleV(position, radius, GOLD);

    DrawCircleLines(
        static_cast<int>(position.x),
        static_cast<int>(position.y),
        radius - 3.0f,
        ORANGE
    );
}

bool Coin::checkCollision(Vector2 playerPosition, float playerRadius)
{
    if (collected)
        return false;
    
    if (CheckCollisionCircles(position, radius, playerPosition, playerRadius))
    {
        collected = true;
        return true;
    }

    return false;
}

bool Coin::isCollected() const
{
    return collected;
}