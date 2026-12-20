#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include "raylib.h"

class AudioManager
{
    private:
        Music backgroundMusic{};
        float musicVolume = 0.3f;

    public:
        void loadResources();
        void unloadResources();

        void playMusic();
        void updateMusic();
        void stopMusic();

        void setMusicVolume(float volume);
        float getMusicVolume() const;
};

#endif