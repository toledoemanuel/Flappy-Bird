#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "raylib.h"
#include "Player.h"

class Obstacle
{
    private:
        // tipo composto (struct) de dados da biblioteca raylib com float x, float y, float width, float height
        Rectangle upper;
        Rectangle lower;
        float speed;
        bool passed;

    public:
        Obstacle(float x, int screenHeight);

        void draw();
        void update(float dt);

        bool isOffScreen() const;
        bool checkCollision(const Player& player) const;

        bool hasPassed() const;
        void markAsPassed();
        bool isBehind(const Player& player) const;
};

#endif