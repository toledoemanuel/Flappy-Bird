#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"

class Renderer
{
    private:
        void drawCenteredText(const char* text, int y, int fontSize, Color color);
        void drawCloud(float x, float y, float scale);
        Texture2D forestBackground{};

    public:
        void drawBackground();
        void drawMenu(int highScore);
        void drawGameOver();
        void drawScore(int points, int highScore);
        void loadResources();
        void unloadResources();
};

#endif