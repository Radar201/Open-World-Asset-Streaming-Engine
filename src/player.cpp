#include "player.h"

// Constructor
Player::Player() : x(0), y(0) {}
Player::Player(int x, int y) : x(x), y(y) {}

// Getters
int Player::getx() {
    return x;
}

int Player::gety() {
    return y;
}