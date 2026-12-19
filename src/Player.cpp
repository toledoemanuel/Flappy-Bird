#include "Player.h"

Player::Player()
{
    position.x = 200;
    position.y = 300;
    radius = 20;
}

void Player::draw()
{
    DrawCircleV(position, radius, YELLOW);
}