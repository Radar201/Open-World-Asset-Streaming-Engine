#include "worldconstants.hpp"
#include "worldposition.hpp"
#include <stdexcept>

/**
 * @brief Default Constructor that initializes the WorldPosition to (0, 0).
 */
WorldPosition::WorldPosition() : x(0), y(0) {}

/**
 * @brief Parameterized Constructor that initializes the WorldPosition to specified coordinates.
 * @param x The X-coordinate of the WorldPosition.
 * @param y The Y-coordinate of the WorldPosition.
 * @throws std::out_of_range if the provided coordinates are outside the valid world range.
 */
WorldPosition::WorldPosition(int x, int y) : x(x), y(y) {
    if (WorldConstants::WORLD_MIN > x || x >= WorldConstants::WORLD_MAX || WorldConstants::WORLD_MIN > y || y >= WorldConstants::WORLD_MAX) {
        throw std::out_of_range("World coordinates are not within range");
    }
}

/**
 * @brief Returns the X-coordinate of the WorldPosition.
 * @return The X-coordinate.
 */
int WorldPosition::getX() const { return x; }

/**
 * @brief Returns the Y-coordinate of the WorldPosition.
 * @return The Y-coordinate.
 */
int WorldPosition::getY() const { return y; }