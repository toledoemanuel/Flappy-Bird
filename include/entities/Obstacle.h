#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <optional>
#include "raylib.h"
#include "entities/Player.h"
#include "entities/Coin.h"

class Obstacle
{
    private:
        // tipo composto (struct) de dados da biblioteca raylib com float x, float y, float width, float height
        Rectangle upper;
        Rectangle lower;
        bool passed;
        std::optional<Coin> coin;

        void drawTrunk(Rectangle rect, const Texture2D& texture) const;

    public:
        Obstacle(float x, int screenHeight, float gap);

        void draw(const Texture2D& woodTexture, const Texture2D& coinTexture) const;
        void update(float dt, float speed);

        bool isOffScreen() const;
        bool checkCollision(const Player& player) const;

        bool hasPassed() const;
        void markAsPassed();
        bool isBehind(const Player& player) const;

        void spawnCoin();
        bool checkCoinCollision(Vector2 playePosition, float playerRadius);
};

#endif