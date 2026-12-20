#pragma once

#include "raylib.h"

class TextureManager
{
    private:
        Texture2D forestBackground{};
        Texture2D woodTexture{};
        Texture2D birdTexture{};
        Texture2D birdDownTexture{};
        Texture2D coinTexture{};

    public:
        void loadResources();
        void unloadResources();

        const Texture2D& getForestBackground() const;
        const Texture2D& getWoodTexture() const;
        const Texture2D& getBirdTexture() const;
        const Texture2D& getBirdDownTexture() const;
        const Texture2D& getCoinTexture() const;
};
