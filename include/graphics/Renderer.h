#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "ui/Button.h"
#include <vector>

struct ScorePopUp
{
    Vector2 position;
    float remainingTime;
    int points; 
}; 

class Renderer
{
    private:
        void drawCenteredText(const char* text, int y, int fontSize, Color color);
        void drawCloud(float x, float y, float scale);

        Texture2D forestBackground{};
        Texture2D woodTexture{};
        Texture2D birdTexture{};
        Texture2D birdDownTexture{};
        Texture2D coinTexture{};

        std::vector<ScorePopUp> scorePopUps;
        static constexpr float popUpDuration = 0.8f;

        Rectangle getVolumeBar() const;
        Button getMenuButton(int index, const char* text) const;
        Button getPauseButton(int index, const char* text) const;

    public:
        void drawBackground();
        void drawMenu(int highScore);
        void drawGameOver(int points, int highScore) const;
        void drawPause(float volume) const;
        void drawScore(int points, int highScore);
        void drawInstructions() const;
        void loadResources();
        void unloadResources();

        const Texture2D& getWoodTexture() const;
        const Texture2D& getBirdTexture() const;
        const Texture2D& getBirdDownTexture() const;
        const Texture2D& getCoinTexture() const;

        void addScorePopup(Vector2 position, int points);
        void updateScorePopups(float dt);
        void drawScorePopups() const;
        void clearScorePopups();

        Rectangle getVolumeDownButton() const;
        Rectangle getVolumeUpButton() const;

        Button getPlayButton() const;
        Button getInstructionsButton() const;
        Button getExitButton() const;
        Button getBackButton() const;

        Button getPauseResumeButton() const;
        Button getPauseRestartButton() const;
        Button getPauseMenuButton() const;

        Button getGameOverRestartButton() const;
        Button getGameOverMenuButton() const;
};

#endif