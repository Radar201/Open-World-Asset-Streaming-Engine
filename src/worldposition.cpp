#include "worldposition.hpp"

using namespace WorldConstants;

explicit WorldPosition::WorldPosition() : x(0), y(0) {}

explicit WorldPosition::WorldPosition(int x, int y) : x(x), y(y) {
    if (WORLD_MIN > x || x >= WORLD_MAX || WORLD_MIN > y || y >= WORLD_MAX) {
        throw std::out_of_range("World coordinates are not within range");
    }
}

int WorldPosition::getX() const { return x; }

int WorldPosition::getY() const { return y; }