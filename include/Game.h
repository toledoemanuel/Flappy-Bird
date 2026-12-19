#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Obstacle.h"

#include <vector>

class Game
{
    private:
        int screenWidth;
        int screenHeight;
        int targetFps;

        Player player;
        std::vector<Obstacle> obstacles;

        float spawnTimer;
        float spawnInterval;

        void update();
        void draw();
        void spawnObstacle();
        bool checkCollision() const;

    public:
        Game();
        ~Game();

        void run();
};

#endif