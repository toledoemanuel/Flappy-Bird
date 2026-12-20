#ifndef GAME_H
#define GAME_H

#include "entities/Player.h"
#include "entities/Obstacle.h"
#include "Score.h"
#include "graphics/Renderer.h"
#include "audio/AudioManager.h"

#include <vector>

enum class GameState
{
    MENU,
    INSTRUCTIONS,
    PLAYING,
    PAUSED,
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
        AudioManager audioManager;

        float spawnTimer;
        float spawnInterval;

        float elapsedTime;

        void update();
        void draw();
        void spawnObstacle();
        bool checkCollision() const;
        void reset();
        void updateScore();

        int getDifficultyLevel() const;
        float getObstacleSpeed() const;
        float getObstacleSpacing() const;
        float getObstacleGap() const;

        bool exitRequested = false;

    public:
        Game();
        ~Game();

        void run();
};


#endif