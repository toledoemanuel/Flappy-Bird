#pragma once

#include "raylib.h"
#include <vector>

class ScorePopupManager
{
    private:
        struct ScorePopUp
        {
            Vector2 position;
            float remainingTime;
            int points;
        };

        std::vector<ScorePopUp> scorePopUps;
        static constexpr float popUpDuration = 0.8f;

    public:
        void add(Vector2 position, int points);
        void update(float dt);
        void draw() const;
        void clear();
};
