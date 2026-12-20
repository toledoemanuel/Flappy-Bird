#pragma once

#include "ui/Button.h"

class InstructionsScreen
{
    private:
        Button getBackButton() const;

    public:
        enum class Action
        {
            NONE,
            BACK
        };

        void draw() const;
        Action readInput() const;
};
