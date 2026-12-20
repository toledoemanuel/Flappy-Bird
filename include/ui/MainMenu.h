#pragma once

#include "ui/Button.h"

class MainMenu
{
    private:
        Button getPlayButton() const;
        Button getInstructionsButton() const;
        Button getExitButton() const;

    public:
        enum class Action
        {
            NONE,
            START,
            INSTRUCTIONS,
            EXIT
        };

        void draw(int highScore) const;
        Action readInput() const;
};
