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

void Renderer::drawPause(float volume) const
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.6f));

    int centerY = height / 2;

    int titleSize = 50;
    int fontSize = 25;
    int lineSpacing = 45;

    // Título
    DrawText(
        "PAUSED",
        (width - MeasureText("PAUSED", titleSize)) / 2,
        centerY - 175,
        titleSize,
        GOLD
    );

    // Opções do menu
    const char* options[] = {
        "Press P to resume",
        "Press R to restart",
        "Press M to return to menu"
    };

    for (int i = 0; i < 3; i++)
    {
        DrawText(
            options[i],
            (width - MeasureText(options[i], fontSize)) / 2,
            centerY - 80 + i * lineSpacing,
            fontSize,
            WHITE
        );
    }

    // Texto do volume
    int percentage = static_cast<int>(volume * 100 + 0.5f);

    const char* volumeText = TextFormat(
        "Music Volume: %d%%", percentage
    );

    DrawText(
        volumeText,
        (width - MeasureText(volumeText, 25)) / 2,
        centerY + 85,
        25,
        GOLD
    );

    // Barra de volume
    Rectangle bar = getVolumeBar();

    DrawRectangleRec(bar, DARKGRAY);

    DrawRectangleRec(
        {bar.x, bar.y, bar.width * volume, bar.height},
        GOLD
    );

    DrawRectangleLinesEx(bar, 1.0f, WHITE);

    // Botões de volume
    Rectangle downButton = getVolumeDownButton();
    Rectangle upButton = getVolumeUpButton();

    DrawRectangleRec(downButton, DARKGRAY);
    DrawRectangleRec(upButton, DARKGRAY);

    DrawRectangleLinesEx(downButton, 2.0f, WHITE);
    DrawRectangleLinesEx(upButton, 2.0f, WHITE);

    // Símbolo do botão de diminuir
    DrawText(
        "-",
        downButton.x + (downButton.width - MeasureText("-", 25)) / 2,
        downButton.y + (downButton.height - 25) / 2,
        25,
        WHITE
    );

    // Símbolo do botão de aumentar
    DrawText(
        "+",
        upButton.x + (upButton.width - MeasureText("+", 25)) / 2,
        upButton.y + (upButton.height - 25) / 2,
        25,
        WHITE
    );

    // Instruções
    const char* instructions =
        "Use LEFT / RIGHT or click to adjust volume";

    DrawText(
        instructions,
        (width - MeasureText(instructions, 18)) / 2,
        bar.y + 40,
        18,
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

Rectangle Renderer::getVolumeBar() const
{
    return {
        GetScreenWidth() / 2.0f - 150.0f,
        GetScreenHeight() / 2.0f + 125.0f,
        300.0f,
        20.0f
    };
}

Rectangle Renderer::getVolumeDownButton() const
{
    Rectangle bar = getVolumeBar();

    return {
        bar.x - 50.0f,
        bar.y - 8.0f,
        36.0f,
        36.0f
    };
}

Rectangle Renderer::getVolumeUpButton() const
{
    Rectangle bar = getVolumeBar();

    return {
        bar.x + bar.width + 14.0f,
        bar.y - 8.0f,
        36.0f,
        36.0f
    };
}