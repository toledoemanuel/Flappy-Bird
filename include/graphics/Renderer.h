#pragma once

#include "entities/Obstacle.h"
#include "graphics/TextureManager.h"
#include <vector>

class Renderer
{
    private:
        void drawCloud(float x, float y, float scale) const;

    public:
        void drawBackground(const Texture2D& forestBackground) const;
        void drawGameplay(const Player& player, const std::vector<Obstacle>& obstacles,
                          const TextureManager& textures) const;
};
