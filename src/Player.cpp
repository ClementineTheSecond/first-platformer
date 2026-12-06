#include "Player.hpp"

#include <cmath>


Player::Player(float windowSizeY)
    : pos({8.f, windowSizeY - (8.f + size.y)}),
    rect(size) 
{
    // Player
    rect.setPosition(pos);
    rect.setFillColor(sf::Color::White);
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
            velocity.y = -200.f; // goes up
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
    rect.setPosition(pos);
}


sf::RectangleShape Player::getSprite() const {
    return rect;
}