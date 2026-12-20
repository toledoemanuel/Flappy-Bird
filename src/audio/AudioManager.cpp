#include "audio/AudioManager.h"
#include <algorithm>

void AudioManager::loadResources()
{
    backgroundMusic = LoadMusicStream("assets/sounds/music.ogg");

    if (IsMusicValid(backgroundMusic))
    {
        backgroundMusic.looping = true;
        setMusicVolume(musicVolume);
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
    // clamp é um método que garante que um valor (nesse caso, volume) esteja entre um intervalo (nesse caso, [0.0f, 1.0f])
    musicVolume = std::clamp(volume, 0.0f, 1.0f);

    if (IsMusicValid(backgroundMusic))
        SetMusicVolume(backgroundMusic, musicVolume);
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

float AudioManager::getMusicVolume() const
{
    return musicVolume;
}