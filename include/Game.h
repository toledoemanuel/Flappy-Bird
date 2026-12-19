#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Obstacle.h"

class Game
{
    private:
        int ScreenWidth;
        int ScreenHeight;
        int targetFps;

        Player player;
        Obstacle Obstacle;

        void update();
        void draw();

    public:
        Game();
        ~Game();

        void run();
};

#endif