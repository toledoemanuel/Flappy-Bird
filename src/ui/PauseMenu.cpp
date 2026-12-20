#include "ui/PauseMenu.h"

void PauseMenu::draw(float volume) const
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

    getVolumeDownButton().draw();
    getVolumeUpButton().draw();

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

Rectangle PauseMenu::getVolumeBar() const
{
    return {
        GetScreenWidth() / 2.0f - 150.0f,
        GetScreenHeight() / 2.0f + 125.0f,
        300.0f,
        20.0f
    };
}

Button PauseMenu::getVolumeDownButton() const
{
    Rectangle bar = getVolumeBar();

    return Button({bar.x - 50.0f, bar.y - 8.0f, 36.0f, 36.0f}, "-");
}

Button PauseMenu::getVolumeUpButton() const
{
    Rectangle bar = getVolumeBar();

    return Button({bar.x + bar.width + 14.0f, bar.y - 8.0f, 36.0f, 36.0f}, "+");
}

Button PauseMenu::getPauseButton(int index, const char* text) const
{
    float buttonWidth = 260.0f;
    float buttonHeight = 40.0f;
    float spacing = 50.0f;

    float x = (GetScreenWidth() - buttonWidth) / 2.0f;

    float y = GetScreenHeight() / 2.0f - 85.0f + index * spacing;

    Rectangle bounds = {x, y, buttonWidth, buttonHeight};

    return Button(bounds, text, 25);
}

PauseMenu::Action PauseMenu::readInput() const
{
    if (IsKeyPressed(KEY_P) || getPauseResumeButton().isClicked())
        return Action::RESUME;

    if (IsKeyPressed(KEY_M) || getPauseMenuButton().isClicked())
        return Action::MENU;

    if (IsKeyPressed(KEY_R) || getPauseRestartButton().isClicked())
        return Action::RESTART;

    if (IsKeyPressed(KEY_RIGHT) || getVolumeUpButton().isClicked())
        return Action::VOLUME_UP;

    if (IsKeyPressed(KEY_LEFT) || getVolumeDownButton().isClicked())
        return Action::VOLUME_DOWN;

    return Action::NONE;
}

Button PauseMenu::getPauseResumeButton() const
{
    return getPauseButton(0, "RESUME (P)");
}

Button PauseMenu::getPauseRestartButton() const
{
    return getPauseButton(1, "RESTART (R)");
}

Button PauseMenu::getPauseMenuButton() const
{
    return getPauseButton(2, "MAIN MENU (M)");
}
