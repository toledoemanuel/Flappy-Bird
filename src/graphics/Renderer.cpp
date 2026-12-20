#include "graphics/Renderer.h"

void Renderer::drawBackground(const Texture2D& forestBackground) const
{
    ClearBackground(SKYBLUE);

    if (forestBackground.id != 0)
    {
        Rectangle source = {
            0.0f,
            0.0f,
            static_cast<float>(forestBackground.width),
            static_cast<float>(forestBackground.height)
        };

        Rectangle destination = {
            0.0f,
            0.0f,
            static_cast<float>(GetScreenWidth()),
            static_cast<float>(GetScreenHeight())
        };

        DrawTexturePro(
            forestBackground,
            source,
            destination,
            {0.0f, 0.0f},
            0.0f,
            WHITE
        );
    }

    drawCloud(105, 125, 1.1f);
    drawCloud(385, 60, 0.8f);
    drawCloud(675, 140, 1.2f);
    drawCloud(580, 320, 0.7f);
}

void Renderer::drawGameplay(const Player& player, const std::vector<Obstacle>& obstacles,
                            const TextureManager& textures) const
{
    for (const Obstacle& obstacle : obstacles)
    {
        obstacle.draw(textures.getWoodTexture(), textures.getCoinTexture());
    }

    player.draw(textures.getBirdTexture(), textures.getBirdDownTexture());
}

void Renderer::drawCloud(float x, float y, float scale) const
{
    Color cloudColor = {247, 251, 255, 255};

    DrawCircleV({x - 30 * scale, y - 3 * scale}, 19 * scale, cloudColor);

    DrawCircleV({x - 8 * scale, y - 18 * scale}, 26 * scale, cloudColor);

    DrawCircleV({x + 20 * scale, y - 10 * scale}, 22 * scale, cloudColor);

    DrawCircleV({x + 37 * scale, y + 5 * scale}, 15 * scale, cloudColor);

    DrawEllipse(static_cast<int>(x), static_cast<int>(y + 7 * scale), 48 * scale, 17 * scale, cloudColor);
}
