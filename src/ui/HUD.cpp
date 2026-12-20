#include "ui/HUD.h"
#include "raylib.h"

void HUD::draw(int points, int highScore) const
{
    DrawText(TextFormat("Score: %d", points), 20, 20, 30, BLACK);
    DrawText(TextFormat("High Score: %d", highScore), 20, 60, 2, BLACK);
}
