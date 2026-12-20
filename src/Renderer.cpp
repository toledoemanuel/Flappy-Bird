#include "Renderer.h"
#include <algorithm>

void Renderer::drawCenteredText(const char* text, int y, int fontSize, Color color)
{
    int textWidth = MeasureText(text, fontSize);

    int x = (GetScreenWidth() - textWidth) / 2;

    DrawText(text, x, y, fontSize, color);
}

void Renderer::drawMenu(int highScore)
{
    drawCenteredText("SKYFLIGHT", 160, 50, DARKBLUE);

    drawCenteredText("Press ENTER to play", 300, 24, BLACK);

    drawCenteredText("SPACEBAR - Boost", 400, 20, DARKGRAY);

    drawCenteredText(TextFormat("High Score: %d", highScore), 460, 20, DARKBLUE);
}

void Renderer::drawGameOver()
{
    drawCenteredText("GAME OVER", 250, 40, RED);
    drawCenteredText("Press R to restart", 310, 20, BLACK);
    drawCenteredText("Press m to return to MENU", 350, 20, BLACK);
}

void Renderer::drawScore(int points, int highScore)
{
    DrawText(TextFormat("Score: %d", points), 20, 20, 30, BLACK);
    DrawText(TextFormat("High Score: %d", highScore), 20, 60, 2-0, BLACK);
}

void Renderer::drawCloud(float x, float y, float scale)
{
    Color cloudColor = {247, 251, 255, 255};

    DrawCircleV({x - 30 * scale, y - 3 * scale}, 19 * scale, cloudColor);

    DrawCircleV({x - 8 * scale, y - 18 * scale}, 26 * scale, cloudColor);

    DrawCircleV({x + 20 * scale, y - 10 * scale}, 22 * scale, cloudColor);

    DrawCircleV({x + 37 * scale, y + 5 * scale}, 15 * scale, cloudColor);

    DrawEllipse(static_cast<int>(x), static_cast<int>(y + 7 * scale), 48 * scale, 17 * scale, cloudColor);
}

void Renderer::drawBackground()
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

void Renderer::drawPause() const
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    DrawRectangle(
        0, 0, width, height,
        Fade(BLACK, 0.6f)
    );

    DrawText(
        "PAUSED",
        (width - MeasureText("PAUSED", 50)) / 2,
        height / 2 - 150,
        50,
        GOLD
    );

    DrawText(
        "Press P to resume",
        (width - MeasureText("Press P to resume", 25)) / 2,
        height / 2 - 40,
        25,
        WHITE
    );

    DrawText(
        "Press R to restart",
        (width - MeasureText("Press R to restart", 25)) / 2,
        height / 2 + 80,
        25,
        WHITE
    );

    DrawText(
        "Press M to return to MENU",
        (width - MeasureText("Press M to return to MENU", 25)) / 2,
        height / 2 + 80,
        25,
        WHITE
    );
}

void Renderer::loadResources()
{
    forestBackground = LoadTexture("assets/textures/forest.png");

    woodTexture = LoadTexture("assets/textures/wood.png");

    birdTexture = LoadTexture("assets/textures/bird.png");
    birdDownTexture = LoadTexture("assets/textures/bird_down.png");

    coinTexture = LoadTexture("assets/textures/coin.png");
}

void Renderer::unloadResources()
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
    }
}

// Retorna uma referência constante pra usar a textura sem transferir a propriedade e alterar seus atributos
const Texture2D& Renderer::getWoodTexture() const
{
    return woodTexture;
}

const Texture2D& Renderer::getBirdTexture() const
{
    return birdTexture;
}

const Texture2D& Renderer::getBirdDownTexture() const
{
    return birdDownTexture;
}

const Texture2D& Renderer::getCoinTexture() const
{
    return coinTexture;
}

void Renderer::addScorePopup(Vector2 position, int points)
{
    position.y -= 25.0f;

    scorePopUps.push_back({
        position,
        popUpDuration,
        points
    });
}

void Renderer::updateScorePopups(float dt)
{
    for (ScorePopUp& popup : scorePopUps)
    {
        popup.position.y -= 50.0f * dt;
        popup.remainingTime -= dt;
    }

    scorePopUps.erase(
        std::remove_if(
            scorePopUps.begin(),
            scorePopUps.end(),
            [](const ScorePopUp& popup)
            {
                return popup.remainingTime <= 0.0f;
            }
        ),
        scorePopUps.end()
    );
}

void Renderer::drawScorePopups() const
{
    for (const ScorePopUp& popUp : scorePopUps)
    {
        float alpha = popUp.remainingTime / popUpDuration;

        const char* text = TextFormat("+%d", popUp.points);

        int fontSize = 24;
        int textWidth = MeasureText(text, fontSize);

        int x = popUp.position.x - textWidth / 2;
        int y = popUp.position.y;

        // Sombra
        DrawText(text, x + 2, y + 2, fontSize, Fade(DARKBROWN, alpha));

        // Texto principal
        DrawText(text, x, y, fontSize, Fade(GOLD, alpha));
    }
}

void Renderer::clearScorePopups()
{
    scorePopUps.clear();
}