#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include "raylib.h"

class AudioManager
{
    private:
        Music backgroundMusic{};
        float musicVolume = 0.3f;
        
        Sound coinSound{};
        Sound flapSound{};
        Sound hitSound{};

    public:
        void loadResources();
        void unloadResources();

        void playMusic();
        void updateMusic();
        void stopMusic();

        void playCoin();
        void playFlap();
        void playHit();

        void setMusicVolume(float volume);
        float getMusicVolume() const;
};

#endif