#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Obstacle.h"
#include "Score.h"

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

        float spawnTimer;
        float spawnInterval;

        void drawMenu();
        void update();
        void draw();
        void spawnObstacle();
        bool checkCollision() const;
        void reset();
        void updateScore();
        void drawCenteredText(const char* text, int y, int fontSize, Color color);

    public:
        Game();
        ~Game();

        void run();
};


#endif