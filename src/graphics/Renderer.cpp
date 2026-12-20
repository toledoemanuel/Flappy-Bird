#include "graphics/Renderer.h"
#include "ui/Button.h"
#include <algorithm>

void Renderer::drawCenteredText(const char* text, int y, int fontSize, Color color)
{
    int textWidth = MeasureText(text, fontSize);

    int x = (GetScreenWidth() - textWidth) / 2;

    DrawText(text, x, y, fontSize, color);
}

void Renderer::drawMenu(int highScore)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    // Escurecimento do cenário
    DrawRectangle(
        0, 0, width, height,
        Fade(BLACK, 0.25f)
    );

    // Painel central
    Rectangle panel = {
        width / 2.0f - 200.0f,
        height / 2.0f - 230.0f,
        400.0f,
        420.0f
    };

    DrawRectangleRec(
        panel,
        Color{28, 48, 38, 230}
    );

    DrawRectangleLinesEx(panel, 3.0f, GOLD);

    // Título
    DrawText(
        "SKYFLIGHT",
        (width - MeasureText("SKYFLIGHT", 45)) / 2,
        height / 2 - 190,
        45,
        GOLD
    );

    // Recorde
    const char* recordText =
        TextFormat("High Score: %d", highScore);

    DrawText(
        recordText,
        (width - MeasureText(recordText, 25)) / 2,
        height / 2 - 115,
        25,
        WHITE
    );

    // Botões
    getPlayButton().draw();
    getInstructionsButton().draw();
    getExitButton().draw();
}

void Renderer::drawGameOver(int points, int highScore) const
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    int centerX = width / 2;
    int centerY = height / 2;

    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.6f));

    Rectangle panel = {
        centerX - 210.0f,
        centerY - 220.0f,
        420.0f,
        420.0f
    };

    DrawRectangleRec(panel, Color{28, 48, 38, 240});
    DrawRectangleLinesEx(panel, 3.0f, GOLD);

    DrawText(
        "GAME OVER",
        (width - MeasureText("GAME OVER", 45)) / 2,
        centerY - 185,
        45,
        Color{239, 130, 114, 255}
    );

    const char* scoreText = TextFormat(
        "Your Score: %d", points
    );

    DrawText(
        scoreText,
        (width - MeasureText(scoreText, 30)) / 2,
        centerY - 100,
        30,
        WHITE
    );

    const char* recordText = TextFormat(
        "High Score: %d", highScore
    );

    DrawText(
        recordText,
        (width - MeasureText(recordText, 25)) / 2,
        centerY - 45,
        25,
        GOLD
    );

    getGameOverRestartButton().draw();
    getGameOverMenuButton().draw();
}

void Renderer::drawPause(float volume) const
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.6f));

    int centerY = height / 2;
    int titleSize = 50;

    DrawText(
        "PAUSED",
        (width - MeasureText("PAUSED", titleSize)) / 2,
        centerY - 175,
        titleSize,
        GOLD
    );

    getPauseResumeButton().draw();
    getPauseRestartButton().draw();
    getPauseMenuButton().draw();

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

    Rectangle bar = getVolumeBar();

    DrawRectangleRec(bar, DARKGRAY);

    DrawRectangleRec(
        {bar.x, bar.y, bar.width * volume, bar.height},
        GOLD
    );

    DrawRectangleLinesEx(bar, 1.0f, WHITE);

    Button downButton(getVolumeDownButton(), "-", 25);
    Button upButton(getVolumeUpButton(), "+", 25);

    downButton.draw();
    upButton.draw();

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

void Renderer::drawInstructions() const
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    DrawRectangle(
        0, 0, width, height,
        Fade(BLACK, 0.7f)
    );

    DrawText(
        "HOW TO PLAY",
        (width - MeasureText("HOW TO PLAY", 40)) / 2,
        80, 40, GOLD
    );

    const char* instructions[] = {
        "SPACE - Fly",
        "P - Pause the game",
        "Avoid obstacles to earn points",
        "Collect coins for 3 extra points",
        "Difficulty increases over time"
    };

    for (int i = 0; i < 5; i++)
    {
        DrawText(
            instructions[i],
            (width - MeasureText(instructions[i], 22)) / 2,
            height / 2 - 130 + i * 50,
            22,
            WHITE
        );
    }

    getBackButton().draw();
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

Button Renderer::getMenuButton(int index, const char* text) const
{
    float buttonWidth = 260.0f;
    float buttonHeight = 50.0f;
    float spacing = 65.0f;

    float x = (GetScreenWidth() - buttonWidth) / 2.0f;
    float y = GetScreenHeight() / 2.0f - 50.0f + index * spacing;

    Rectangle bounds = {x, y, buttonWidth, buttonHeight};

    return Button(bounds, text, 25);
}

Button Renderer::getPlayButton() const
{
    return getMenuButton(0, "PLAY");
}

Button Renderer::getInstructionsButton() const
{
    return getMenuButton(1, "HOW TO PLAY");
}

Button Renderer::getExitButton() const
{
    return getMenuButton(2, "EXIT");
}

Button Renderer::getBackButton() const
{
    return getMenuButton(3, "BACK");
}

Button Renderer::getPauseButton(int index, const char* text) const
{
    float buttonWidth = 260.0f;
    float buttonHeight = 40.0f;
    float spacing = 50.0f;

    float x = (GetScreenWidth() - buttonWidth) / 2.0f;

    float y = GetScreenHeight() / 2.0f - 85.0f + index * spacing;

    Rectangle bounds = {x, y, buttonWidth, buttonHeight};

    return Button(bounds, text, 25);
}

Button Renderer::getPauseResumeButton() const
{
    return getPauseButton(0, "RESUME (P)");
}

Button Renderer::getPauseRestartButton() const
{
    return getPauseButton(1, "RESTART (R)");
}

Button Renderer::getPauseMenuButton() const
{
    return getPauseButton(2, "MAIN MENU (M)");
}

Button Renderer::getGameOverRestartButton() const
{
    return getMenuButton(1, "PLAY AGAIN (R)");
}

Button Renderer::getGameOverMenuButton() const
{
    return getMenuButton(2, "MAIN MENU (M)");
}