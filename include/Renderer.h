#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"

class Renderer
{
    private:
        void drawCenteredText(const char* text, int y, int fontSize, Color color);
        void drawCloud(float x, float y, float scale);

        Texture2D forestBackground{};
        Texture2D woodTexture{};
        Texture2D birdTexture{};
        Texture2D birdDownTexture{};
        Texture2D coinTexture{};

    public:
        void drawBackground();
        void drawMenu(int highScore);
        void drawGameOver();
        void drawScore(int points, int highScore);
        void loadResources();
        void unloadResources();

        const Texture2D& getWoodTexture() const;
        const Texture2D& getBirdTexture() const;
        const Texture2D& getBirdDownTexture() const;
        const Texture2D& getCoinTexture() const;
};

#endif