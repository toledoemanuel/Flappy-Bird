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

    coinSound = LoadSound("assets/sounds/coin.wav");
    flapSound = LoadSound("assets/sounds/flap.wav");
    hitSound = LoadSound("assets/sounds/hit.wav");

    if (IsSoundValid(coinSound))
        SetSoundVolume(coinSound, 0.6f);
    
    if (IsSoundValid(flapSound))
        SetSoundVolume(flapSound, 0.4f);

    if (IsSoundValid(hitSound))
        SetSoundVolume(hitSound, 0.6f);
}

void AudioManager::playMusic()
{
    if (IsMusicValid(backgroundMusic))  
        PlayMusicStream(backgroundMusic);
}

void AudioManager::playCoin()
{
    if (IsSoundValid(coinSound))
        PlaySound(coinSound);
}

void AudioManager::playFlap()
{
    if (IsSoundValid(flapSound))
        PlaySound(flapSound);
}

void AudioManager::playHit()
{
    if (IsSoundValid(hitSound))
        PlaySound(hitSound);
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

    if (IsSoundValid(coinSound))
    {
        UnloadSound(coinSound);
        coinSound = {};
    }

    if (IsSoundValid(flapSound))
    {
        UnloadSound(flapSound);
        flapSound = {};
    }

    if (IsSoundValid(hitSound))
    {
        UnloadSound(hitSound);
        hitSound = {};
    }
}

float AudioManager::getMusicVolume() const
{
    return musicVolume;
}