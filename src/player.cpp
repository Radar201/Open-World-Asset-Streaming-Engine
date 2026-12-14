#include "worldconstants.hpp"
#include "player.hpp"

/**
 * @brief Default Constructor that initializes the Player's position to the origin (0, 0).
 */
Player::Player() : position(WorldPosition()) {}

/**
 * @brief Parameterized Constructor that initializes the Player's position to a specified WorldPosition.
 * @param pos The WorldPosition to initialize the Player's position.
 */
Player::Player(const WorldPosition& pos) : position(pos) {}

/**
 * @brief Returns the current position of the Player.
 * @return The Player's current position.
 */
WorldPosition Player::getPosition() const { return position; }

/**
 * @brief Moves the Player along the X-axis.
 * @param X The amount to move the Player along the X-axis.
 * @return true if the movement is valid, false otherwise.
 */
bool Player::moveX(int X) {
    int newX = position.getX() + X;
    if (newX < WorldConstants::WORLD_MIN || newX >= WorldConstants::WORLD_MAX) {
        return false;
    }
    position = WorldPosition(newX, position.getY());
    return true;
}

/**
 * @brief Moves the Player along the Y-axis.
 * @param Y The amount to move the Player along the Y-axis.
 * @return true if the movement is valid, false otherwise.
 */
bool Player::moveY(int Y) {
    int newY = position.getY() + Y;
    if (newY < WorldConstants::WORLD_MIN || newY >= WorldConstants::WORLD_MAX) {
        return false;
    }
    position = WorldPosition(position.getX(), newY);
    return true;
}

/**
 * @brief Sets the position of the Player.
 * @param pos The new position of the Player.
 */
void Player::setPosition(const WorldPosition& pos) {
    position = pos;
}

/**
 * @brief Handles player movement based on user input.
 * @param d The direction of movement ('w', 'a', 's', 'd').
 * @return true if the movement is valid, false otherwise.
 */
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