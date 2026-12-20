#ifndef COIN_H
#define COIN_H

#include "raylib.h"

class Coin
{
    private:
        Vector2 position;

        float baseY;
        float radius;

        float animationTimer;
        float amplitude;
        float frequency;

        bool collected;

    public:
        Coin(float x, float y);

        void update(float dt, float x);
        void draw(const Texture2D& texture) const;

        bool checkCollision(Vector2 playerPosition, float playerRadius);

        bool isCollected() const;
};

#endif