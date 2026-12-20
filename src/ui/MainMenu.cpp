#include "ui/MainMenu.h"
#include "ui/MenuLayout.h"

void MainMenu::draw(int highScore) const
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

MainMenu::Action MainMenu::readInput() const
{
    if (IsKeyPressed(KEY_ENTER) || getPlayButton().isClicked())
        return Action::START;

    if (getInstructionsButton().isClicked())
        return Action::INSTRUCTIONS;

    if (getExitButton().isClicked())
        return Action::EXIT;

    return Action::NONE;
}

Button MainMenu::getPlayButton() const
{
    return MenuLayout::button(0, "PLAY");
}

Button MainMenu::getInstructionsButton() const
{
    return MenuLayout::button(1, "HOW TO PLAY");
}

Button MainMenu::getExitButton() const
{
    return MenuLayout::button(2, "EXIT");
}
