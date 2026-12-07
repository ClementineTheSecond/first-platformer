#include "Player.hpp"

#include <cmath>


Player::Player(float windowSizeY, sf::Sprite& spr)
    : pos({100.f, windowSizeY - size.y}),
    sprite(spr)
{
    // Sprite
    sprite.setPosition(pos);
}


void Player::moveX(float dt, bool leftPressed, bool rightPressed, bool isGrounded) {
    if (leftPressed) {
        if (!rightPressed) {
            velocity.x = std::max(-200.f, velocity.x - runningAccel * dt);
        }
    } else {
        if (rightPressed) {
            velocity.x = std::min(200.f, velocity.x + runningAccel * dt);
        } else {
            if (isGrounded) {
                applyFriction(dt, groundFriction);
            } else {
                applyFriction(dt, airFriction);
            }
        }
    }

    pos.x += velocity.x * dt;
}

void Player::applyFriction(float dt, float friction) {
    if (velocity.x > 0.f) {
        velocity.x = std::max(0.f, velocity.x - friction * dt);
    }
    if (velocity.x < 0.f) {
        velocity.x = std::min(0.f, velocity.x + friction * dt);
    }
}


void Player::moveY(float dt, bool upPressed, bool& isGrounded) {
    if (isGrounded) {
        if (upPressed) {
            isGrounded = false;
            velocity.y = jump; // goes up
        }
    } else {
        // Gravity
        velocity.y += gravity * dt; // goes down
    }

    pos.y += velocity.y * dt;
}

bool Player::hasHitGround(float viewSizeY) {
    if (pos.y > (viewSizeY - size.y)) {
        pos.y = viewSizeY - size.y;
        velocity.y = 0.f;
        return true; // isGrounded
    }
    return false; // isGrounded
}


void Player::setPosition() {
    sprite.setPosition(pos);
}


sf::Vector2f Player::getCenter() {
    return pos + size / 2.f;
}

sf::Sprite Player::getSprite() {
    return sprite;
}