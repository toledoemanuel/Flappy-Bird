#ifndef BUTTON_H
#define BUTTON_H

#include "raylib.h"
#include <string>

class Button
{
    private:
        Rectangle bounds;
        std::string text;

        int fontSize;

        Color normalColor;
        Color hoverColor;

    public:
        Button(Rectangle bounds, const std::string& text, int fontSize = 25);

        void draw() const;

        bool isHovered() const;
        bool isClicked() const;
};

#endif