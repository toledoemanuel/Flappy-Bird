#include "entities/Coin.h"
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

void Coin::draw(const Texture2D& texture) const
{
    if (collected)
        return;

    // Caso a textura não seja carregada
    if (texture.id == 0)
    {
        DrawCircleV(position, radius, GOLD);
        return;
    }

    Rectangle source = {
        0.0f,
        0.0f,
        (float)texture.width,
        (float)texture.height
    };

    Rectangle destination = {
        position.x - radius,
        position.y - radius,
        radius * 2.0f,
        radius * 2.0f
    };
    
    Vector2 origin = {0.0f, 0.0f};

    DrawTexturePro(
        texture,
        source,
        destination,
        origin,
        0.0f,
        WHITE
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