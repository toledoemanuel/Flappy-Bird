#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

class Player
{
    private:
        // tipo composto (struct) de dados da biblioteca raylib que tem um float x e float y
        Vector2 position;
        float radius;

    public:
        Player();

        void draw();
};

#endif