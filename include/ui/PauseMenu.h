#pragma once

#include "ui/Button.h"

class PauseMenu
{
    private:
        Button getPauseResumeButton() const;
        Button getPauseRestartButton() const;
        Button getPauseMenuButton() const;
        Button getPauseButton(int index, const char* text) const;
        Rectangle getVolumeBar() const;
        Button getVolumeDownButton() const;
        Button getVolumeUpButton() const;

    public:
        enum class Action
        {
            NONE,
            RESUME,
            RESTART,
            MENU,
            VOLUME_UP,
            VOLUME_DOWN
        };

        void draw(float volume) const;
        Action readInput() const;
};
