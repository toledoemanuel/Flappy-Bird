#include "Player.h"

Player::Player()
{
    position.x = 200;
    position.y = 300;
    radius = 20;

    velocity = 0.0f;
    gravity = 800.0f;
}

void Player::draw()
{
    DrawCircleV(position, radius, YELLOW);
}

void Player::update(float dt)
{
    // dt = 1 / FPS, nesse caso definido em 60. Unidade de medida é segundos.
    velocity += gravity * dt;
    position.y += velocity * dt;
}