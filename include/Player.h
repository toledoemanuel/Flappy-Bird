#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

class Player
{
    private:
        // tipo composto (struct) de dados da biblioteca raylib que tem um float x e float y
        Vector2 position;
        float radius;
        float velocity;
        float gravity;
        float jumpForce;
        float rotation;

    public:
        Player();

        void draw(const Texture2D& texture);
        void update(float dt);
        void jump();
        void reset();

        Vector2 getPosition() const;
        float getRadius() const; 
};

#endif