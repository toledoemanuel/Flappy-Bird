#pragma once

#include "audio/AudioManager.h"
#include "core/Gameplay.h"
#include "graphics/Renderer.h"
#include "graphics/ScorePopupManager.h"
#include "graphics/TextureManager.h"
#include "ui/GameOverScreen.h"
#include "ui/HUD.h"
#include "ui/InstructionsScreen.h"
#include "ui/MainMenu.h"
#include "ui/PauseMenu.h"

enum class GameState
{
    MENU,
    INSTRUCTIONS,
    PLAYING,
    PAUSED,
    GAME_OVER
};

class Game
{
    private:
        static constexpr int screenWidth = 800;
        static constexpr int screenHeight = 600;
        static constexpr int targetFps = 60;

        GameState state = GameState::MENU;
        bool exitRequested = false;

        Gameplay gameplay{screenWidth, screenHeight};
        Renderer renderer;
        TextureManager textures;
        ScorePopupManager scorePopups;
        AudioManager audioManager;

        MainMenu mainMenu;
        InstructionsScreen instructionsScreen;
        PauseMenu pauseMenu;
        GameOverScreen gameOverScreen;
        HUD hud;

        void update();
        void draw();
        void startGame();

    public:
        Game();
        ~Game();

        void run();
};
