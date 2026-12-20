#include "ui/InstructionsScreen.h"
#include "ui/MenuLayout.h"

void InstructionsScreen::draw() const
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

InstructionsScreen::Action InstructionsScreen::readInput() const
{
    if (getBackButton().isClicked() || IsKeyPressed(KEY_M))
        return Action::BACK;

    return Action::NONE;
}

Button InstructionsScreen::getBackButton() const
{
    return MenuLayout::button(3, "BACK");
}
