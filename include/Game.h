#ifndef GAME_H
#define GAME_H

#include "Player.h"

class Game
{
    private:
        Player player;
        int ScreenWidth;
        int ScreenHeight;
        int targetFps;

        void update();
        void draw();

    public:
        Game();
        ~Game();

        void run();
};

#endif