#include "ui/Button.h"

Button::Button(Rectangle bounds, const std::string& text, int fontSize)
{
    this->bounds = bounds;
    this->text = text;
    this->fontSize = fontSize;

    normalColor = {38, 59, 44, 255};
    hoverColor = {73, 118, 83, 255};
}

bool Button::isHovered() const
{
    return CheckCollisionPointRec(GetMousePosition(), bounds);
}

bool Button::isClicked() const
{
    return isHovered() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void Button::draw() const
{
    bool hovered = isHovered();

    Color backgroundColor = hovered ? hoverColor : normalColor;

    Color borderColor = hovered ? GOLD : WHITE;

    Color textColor = hovered ? GOLD : WHITE;

    // Fundo do botão
    DrawRectangleRec(bounds, backgroundColor);

    // Contorno do botão
    DrawRectangleLinesEx(bounds, 2.0f, borderColor);

    // Centralização do texto
    int textWidth = MeasureText(text.c_str(), fontSize);

    int textX = bounds.x + (bounds.width - textWidth) / 2;

    int textY = bounds.y + (bounds.height - fontSize) / 2;

    DrawText(
        text.c_str(),
        textX,
        textY,
        fontSize,
        textColor
    );
}