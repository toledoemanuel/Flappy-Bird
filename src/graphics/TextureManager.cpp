#include "graphics/TextureManager.h"

void TextureManager::loadResources()
{
    forestBackground = LoadTexture("assets/textures/forest.png");

    woodTexture = LoadTexture("assets/textures/wood.png");

    birdTexture = LoadTexture("assets/textures/bird.png");
    birdDownTexture = LoadTexture("assets/textures/bird_down.png");

    coinTexture = LoadTexture("assets/textures/coin.png");
}

void TextureManager::unloadResources()
{
    if (forestBackground.id != 0)
    {
        UnloadTexture(forestBackground);
        forestBackground = {};
    }

    if (woodTexture.id != 0)
    {
        UnloadTexture(woodTexture);
        woodTexture = {};
    }

    if (birdTexture.id != 0)
    {
        UnloadTexture(birdTexture);
        birdTexture = {};
    }

    if (birdDownTexture.id != 0)
    {
        UnloadTexture(birdDownTexture);
        birdDownTexture = {};
    }

    if (coinTexture.id != 0)
    {
        UnloadTexture(coinTexture);
        coinTexture = {};
    }
}

const Texture2D& TextureManager::getWoodTexture() const
{
    return woodTexture;
}

const Texture2D& TextureManager::getBirdTexture() const
{
    return birdTexture;
}

const Texture2D& TextureManager::getBirdDownTexture() const
{
    return birdDownTexture;
}

const Texture2D& TextureManager::getCoinTexture() const
{
    return coinTexture;
}

const Texture2D& TextureManager::getForestBackground() const
{
    return forestBackground;
}
