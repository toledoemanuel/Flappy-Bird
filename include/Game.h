#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Obstacle.h"
#include "Score.h"
#include "Renderer.h"

#include <vector>

enum class GameState
{
    MENU,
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
        Score score;
        std::vector<Obstacle> obstacles;
        Renderer renderer;

        float spawnTimer;
        float spawnInterval;

        void update();
        void draw();
        void spawnObstacle();
        bool checkCollision() const;
        void reset();
        void updateScore();

        int getDifficultyLevel() const;
        float getObstacleSpeed() const;

    public:
        Game();
        ~Game();

        void run();
};


#endif