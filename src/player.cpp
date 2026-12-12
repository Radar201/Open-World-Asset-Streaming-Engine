#include "worldconstants.hpp"
#include "player.hpp"

// Constructors
Player::Player() : position(WorldPosition()) {}

Player::Player(const Player& p) : position(p.getPosition()) {}

Player::Player(const WorldPosition& pos) : position(pos) {}

// Getters
WorldPosition Player::getPosition() const { return position; }

// Movement Validation in World Coordinates
bool Player::moveX(int X) {
    int newX = position.getX() + X;
    if (newX < WorldConstants::WORLD_MIN || newX >= WorldConstants::WORLD_MAX) {
        return false;
    }
    position = WorldPosition(newX, position.getY());
    return true;
}

bool Player::moveY(int Y) {
    int newY = position.getY() + Y;
    if (newY < WorldConstants::WORLD_MIN || newY >= WorldConstants::WORLD_MAX) {
        return false;
    }
    position = WorldPosition(position.getX(), newY);
    return true;
}

void Player::setPosition(const WorldPosition& pos) {
    position = pos;
}

// Switch case for movement based on input from user
bool Player::movement(char d) {
    switch (d) {
        case 'w':
            return moveY(WorldConstants::PLAYER_SPEED);
        case 's':
            return moveY(-WorldConstants::PLAYER_SPEED);
        case 'a':
            return moveX(-WorldConstants::PLAYER_SPEED);
        case 'd':
            return moveX(WorldConstants::PLAYER_SPEED);
        default:
            return false;
    }
}