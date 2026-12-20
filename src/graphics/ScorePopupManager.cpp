#include "graphics/ScorePopupManager.h"
#include <algorithm>

void ScorePopupManager::add(Vector2 position, int points)
{
    position.y -= 25.0f;

    scorePopUps.push_back({
        position,
        popUpDuration,
        points
    });
}

void ScorePopupManager::update(float dt)
{
    for (ScorePopUp& popup : scorePopUps)
    {
        popup.position.y -= 50.0f * dt;
        popup.remainingTime -= dt;
    }

    scorePopUps.erase(
        std::remove_if(
            scorePopUps.begin(),
            scorePopUps.end(),
            [](const ScorePopUp& popup)
            {
                return popup.remainingTime <= 0.0f;
            }
        ),
        scorePopUps.end()
    );
}

void ScorePopupManager::draw() const
{
    for (const ScorePopUp& popUp : scorePopUps)
    {
        float alpha = popUp.remainingTime / popUpDuration;

        const char* text = TextFormat("+%d", popUp.points);

        int fontSize = 24;
        int textWidth = MeasureText(text, fontSize);

        int x = popUp.position.x - textWidth / 2;
        int y = popUp.position.y;

        // Sombra
        DrawText(text, x + 2, y + 2, fontSize, Fade(DARKBROWN, alpha));

        // Texto principal
        DrawText(text, x, y, fontSize, Fade(GOLD, alpha));
    }
}

void ScorePopupManager::clear()
{
    scorePopUps.clear();
}
