#include "Renderer.h"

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
