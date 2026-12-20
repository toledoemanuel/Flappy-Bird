#include "entities/Obstacle.h"
#include <algorithm>

Obstacle::Obstacle(float x, int screenHeight, float gap)
{
    float width = 60.0f;

    float upperHeight = GetRandomValue(80, static_cast<int>(screenHeight - gap - 80));
    
    passed = false;

    upper.x = x;
    upper.y = 0;
    upper.width = width;
    upper.height = upperHeight;

    lower.x = x;
    lower.y = upperHeight + gap;
    lower.width = width;
    lower.height = screenHeight - lower.y;
}

void Obstacle::drawTrunk(Rectangle rect, const Texture2D& texture) const
{
    if (texture.id == 0 || texture.width <= 0 || texture.height <= 0)
    {
        DrawRectangleRec(rect, BROWN);
        return;
    }

    float scale = rect.width / texture.width;
    float tileHeight = texture.height * scale;

    for (float offset = 0; offset < rect.height; offset += tileHeight)
    {
        float height = std::min(tileHeight, rect.height - offset);

        Rectangle source = {
            0.0f,
            0.0f,
            static_cast<float>(texture.width),
            height / scale
        };

        Rectangle destination = {
            rect.x,
            rect.y + offset,
            rect.width,
            height
        };

        DrawTexturePro(
            texture,
            source,
            destination,
            {0.0f, 0.0f},
            0.0f,
            WHITE
        );
    }
}

void Obstacle::draw(const Texture2D& woodTexture, const Texture2D& coinTexture) const
{
    drawTrunk(upper, woodTexture);
    drawTrunk(lower, woodTexture);

    if (coin.has_value())
        coin->draw(coinTexture);
}

void Obstacle::update(float dt, float speed)
{
    upper.x -= speed * dt;
    lower.x -= speed * dt;

    if (coin.has_value())
        coin->update(dt, upper.x + upper.width / 2.0f);
}

bool Obstacle::isOffScreen() const
{
    return upper.x + upper.width <= 0;
}

// Passamos um const para não passar uma cópia desnecessária e evitar que ele possa ser modificado dentro do método
bool Obstacle::checkCollision(const Player& player) const
{
    return CheckCollisionCircleRec(
        player.getPosition(), player.getRadius(), upper
    ) ||
    CheckCollisionCircleRec(
        player.getPosition(), player.getRadius(), lower
    );
}

bool Obstacle::hasPassed() const
{
    return passed;
}

void Obstacle::markAsPassed()
{
    passed = true;    
}

bool Obstacle::isBehind(const Player& player) const
{
    return upper.x + upper.width < player.getPosition().x - player.getRadius();
}

void Obstacle::spawnCoin()
{
    float coinX = upper.x + upper.width / 2.0f;
    
    float gapStart = upper.y + upper.height;
    float gapEnd = lower.y;

    float coinY = (gapStart + gapEnd) / 2.0f;

    coin.emplace(coinX, coinY);
}

bool Obstacle::checkCoinCollision(Vector2 playerPosition, float playerRadius)
{
    if (coin.has_value())
    {
        return coin->checkCollision(
            playerPosition, playerRadius
        );
    }

    return false;
}