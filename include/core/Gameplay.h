#pragma once

#include "entities/Obstacle.h"
#include "entities/Player.h"
#include "core/Score.h"
#include <vector>

class Gameplay
{
    private:
        int screenWidth;
        int screenHeight;

        Player player;
        Score score;
        std::vector<Obstacle> obstacles;
        float spawnTimer = 0.0f;
        float elapsedTime = 0.0f;

        void spawnObstacle();
        bool checkCollision() const;
        void updateScore();

        int getDifficultyLevel() const;
        float getObstacleSpeed() const;
        float getObstacleSpacing() const;
        float getObstacleGap() const;

    public:
        static constexpr int coinPoints = 3;

        struct UpdateResult
        {
            bool collided;
            int coinsCollected;
        };

        Gameplay(int screenWidth, int screenHeight);
        void reset();
        UpdateResult update(float dt, bool jumpRequested);

        const Player& getPlayer() const;
        const std::vector<Obstacle>& getObstacles() const;
        const Score& getScore() const;
};
