#include "Player.h"

Player::Player()
{
    position.x = 200;
    position.y = 300;
    radius = 20;

    velocity = 0.0f;
    gravity = 800.0f;
    jumpForce = 350.0f;
}

Vector2 Player::getPosition() const
{
    return position;
}

float Player::getRadius() const
{
    return radius;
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

void Player::jump()
{
    // não usamos -=, pois não queremos que a velocidade atual dependa da velocidade anterior.
    // nesse caso, ao apertar espaço várias vezes a velocidade se acumularia indefinidamente
    velocity = -jumpForce;
}

void Player::reset()
{
    position.x = 200;
    position.y = 300;
    velocity = 0.0f;
}