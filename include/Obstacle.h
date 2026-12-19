#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "raylib.h"

class Obstacle
{
    private:
        // tipo composto (struct) de dados da biblioteca raylib com float x, float y, float width, float height
        Rectangle upper;
        Rectangle lower;
        float speed;

    public:
        Obstacle(float x, int screenHeight);

        void draw();
        void update(float dt);

        bool isOffScreen() const;
};

#endif