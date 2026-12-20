#include "ui/GameOverScreen.h"
#include "ui/MenuLayout.h"

void GameOverScreen::draw(int points, int highScore) const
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

GameOverScreen::Action GameOverScreen::readInput() const
{
    if (IsKeyPressed(KEY_R) || getGameOverRestartButton().isClicked())
        return Action::RESTART;

    if (IsKeyPressed(KEY_M) || getGameOverMenuButton().isClicked())
        return Action::MENU;

    return Action::NONE;
}

Button GameOverScreen::getGameOverRestartButton() const
{
    return MenuLayout::button(1, "PLAY AGAIN (R)");
}

Button GameOverScreen::getGameOverMenuButton() const
{
    return MenuLayout::button(2, "MAIN MENU (M)");
}
