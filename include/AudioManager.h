#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include "raylib.h"

class AudioManager
{
    private:
        Music backgroundMusic{};

    public:
        void loadResources();
        void unloadResources();

        void playMusic();
        void updateMusic();
        void stopMusic();

        void setMusicVolume(float volume);
};

#endif