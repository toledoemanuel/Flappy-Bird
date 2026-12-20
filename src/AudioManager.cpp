#include "AudioManager.h"

void AudioManager::loadResources()
{
    backgroundMusic = LoadMusicStream("assets/sounds/music.ogg");

    if (IsMusicValid(backgroundMusic))
    {
        backgroundMusic.looping = true;
        setMusicVolume(0.3f);
    }
}

void AudioManager::playMusic()
{
    if (IsMusicValid(backgroundMusic))  
        PlayMusicStream(backgroundMusic);
}

void AudioManager::updateMusic()
{
    if (IsMusicValid(backgroundMusic))
        UpdateMusicStream(backgroundMusic);
}

void AudioManager::stopMusic()
{
    if (IsMusicValid(backgroundMusic))
        StopMusicStream(backgroundMusic);
}

void AudioManager::setMusicVolume(float volume)
{
    if (IsMusicValid(backgroundMusic))
        SetMusicVolume(backgroundMusic, volume);
}

void AudioManager::unloadResources()
{
    if (IsMusicValid(backgroundMusic))
    {
        StopMusicStream(backgroundMusic);
        UnloadMusicStream(backgroundMusic);
        backgroundMusic = {};
    }
}