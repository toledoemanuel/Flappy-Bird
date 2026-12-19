#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Obstacle.h"

#include <vector>

enum class GameState
{
    PLAYING,
    GAME_OVER
};

class Game
{
    private:
        int screenWidth;
        int screenHeight;
        int targetFps;
        GameState state;

        Player player;
        std::vector<Obstacle> obstacles;

        float spawnTimer;
        float spawnInterval;


        void update();
        void draw();
        void spawnObstacle();
        bool checkCollision() const;
        void reset();

    public:
        Game();
        ~Game();

        void run();
};


#endif