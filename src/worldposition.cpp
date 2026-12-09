#include "worldconstants.hpp"
#include "worldposition.hpp"
#include <stdexcept>

WorldPosition::WorldPosition() : x(0), y(0) {}

WorldPosition::WorldPosition(int x, int y) : x(x), y(y) {
    if (WorldConstants::WORLD_MIN > x || x >= WorldConstants::WORLD_MAX || WorldConstants::WORLD_MIN > y || y >= WorldConstants::WORLD_MAX) {
        throw std::out_of_range("World coordinates are not within range");
    }
}

int WorldPosition::getX() const { return x; }

int WorldPosition::getY() const { return y; }