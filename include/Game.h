#ifndef GAME_H
#define GAME_H

class Game
{
    private:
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