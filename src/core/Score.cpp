#include "core/Score.h"
#include <fstream>

Score::Score()
{
    points = 0;
    highScore = 0;
    loadHighScore();
}

int Score::getPoints() const
{
    return points;
}

int Score::getHighScore() const
{
    return highScore;
}

void Score::increment(int amount)
{
    points += amount;

    if (points > highScore)
    {
        highScore = points;
        saveHighScore();
    }
}

void Score::reset()
{
    points = 0;
}

void Score::loadHighScore()
{
    std::ifstream file("highscore.txt");

    int savedScore;

    if (file >> savedScore && savedScore >= 0)
        highScore = savedScore;
}

void Score::saveHighScore() const
{
    std::ofstream file("highscore.txt");

    if (file.is_open())
        file << highScore;
}

