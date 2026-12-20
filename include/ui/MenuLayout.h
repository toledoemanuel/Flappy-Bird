#pragma once

#include "ui/Button.h"

namespace MenuLayout
{
    inline Button button(int index, const char* text)
    {
        float buttonWidth = 260.0f;
        float buttonHeight = 50.0f;
        float spacing = 65.0f;

        float x = (GetScreenWidth() - buttonWidth) / 2.0f;
        float y = GetScreenHeight() / 2.0f - 50.0f + index * spacing;

        Rectangle bounds = {x, y, buttonWidth, buttonHeight};

        return Button(bounds, text, 25);
    }
}
