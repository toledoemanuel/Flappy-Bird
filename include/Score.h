#ifndef SCORE_H
#define SCORE_H

class Score
{
    private:
        int points;
        int highScore;

    public:
        Score();

        int getPoints() const;
        int getHighScore() const;

        void increment();
        void reset();

        void loadHighScore();
        void saveHighScore() const;
};

#endif