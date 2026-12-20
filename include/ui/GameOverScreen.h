#pragma once

#include "ui/Button.h"

class GameOverScreen
{
    private:
        Button getGameOverRestartButton() const;
        Button getGameOverMenuButton() const;

    public:
        enum class Action
        {
            NONE,
            RESTART,
            MENU
        };

        void draw(int points, int highScore) const;
        Action readInput() const;
};
