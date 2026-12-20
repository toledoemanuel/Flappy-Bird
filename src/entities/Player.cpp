#include "entities/Player.h"
#include <algorithm>
#include <iostream>

Player::Player()
{
    position.x = 200;
    position.y = 300;
    radius = 20;

    velocity = 0.0f;
    gravity = 800.0f;
    jumpForce = 350.0f;
    rotation = 0.0f;

    animationFrame = 0;
    animationTimer = 0.0f;
    frameDuration = 0.12f;
}

Vector2 Player::getPosition() const
{
    return position;
}

float Player::getRadius() const
{
    return radius;
}

void Player::draw(const Texture2D& wingsUp, const Texture2D& wingsDown) const
{
    const Texture2D& texture = (animationFrame == 1 && wingsDown.id != 0) ? wingsDown : wingsUp;

    if (texture.id == 0 || texture.width <= 0 || texture.height <= 0)
    {
        DrawCircleV(position, radius, YELLOW);
        return;
    }

    float visualScale = 2.0f;

    float scale = (2.0f * radius * visualScale) / std::max(texture.width, texture.height);

    float width = texture.width * scale;
    float height = texture.height * scale;

    Rectangle source = {
        0.0f,
        0.0f,
        static_cast<float>(texture.width),
        static_cast<float>(texture.height)
    };

    Rectangle destination = {
        position.x,
        position.y,
        width,
        height
    };

    Vector2 origin = {
        width / 2.0f,
        height / 2.0f
    };

    DrawTexturePro(
        texture,
        source,
        destination,
        origin,
        rotation,
        WHITE
    );
}

void Player::update(float dt)
{
    // dt = 1 / FPS, nesse caso definido em 60. Unidade de medida é segundos.
    velocity += gravity * dt;
    position.y += velocity * dt;

    float targetRotation = std::clamp(
        velocity * 0.1f,
        -30.0f,
        60.0f
    );

    rotation += (targetRotation - rotation) * std::min(10.0f * dt, 1.0f);

    updateAnimation(dt);
}

void Player::updateAnimation(float dt)
{
    animationTimer += dt;

    while (animationTimer >= frameDuration)
    {
        animationTimer -= frameDuration;

        // Usamos % 2 porque isso dá como resultado 0 ou 1, indicando os possíveis frames da asa, atualmente são 2
        animationFrame = (animationFrame + 1) % 2;
    }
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
    rotation = 0.0f;
    animationFrame = 0;
    animationTimer = 0.0f;
}