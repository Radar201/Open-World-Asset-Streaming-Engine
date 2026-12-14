#include "worldconstants.hpp"
#include "chunkposition.hpp"
#include <stdexcept>

/**
 * @brief Default Constructor that initializes the ChunkPosition to the center of the world.
 */
ChunkPosition::ChunkPosition() : x((WorldConstants::CHUNKS_PER_AXIS - 1) / 2), y((WorldConstants::CHUNKS_PER_AXIS - 1) / 2) {}

/**
 * @brief Parameterized Constructor that initializes the ChunkPosition to specified coordinates.
 * @param x The X-coordinate of the ChunkPosition.
 * @param y The Y-coordinate of the ChunkPosition.
 * @throws std::out_of_range if the provided coordinates are outside the valid chunk range.
 */
ChunkPosition::ChunkPosition(int x, int y) : x(x), y(y) {
    if (0 > x || x >= WorldConstants::CHUNKS_PER_AXIS || 0 > y || y >= WorldConstants::CHUNKS_PER_AXIS) {
        throw std::out_of_range("Chunk coordinates are not within range");
    }
}

/**
 * @brief Returns the X-coordinate of the ChunkPosition.
 * @return The X-coordinate.
 */
int ChunkPosition::getX() const { return x; }

/**
 * @brief Returns the Y-coordinate of the ChunkPosition.
 * @return The Y-coordinate.
 */
int ChunkPosition::getY() const { return y; }

/**
 * @brief Equality operator to compare two ChunkPosition objects.
 * @param pos The ChunkPosition object to compare with.
 * @return true if both ChunkPosition objects have the same coordinates, false otherwise.
 */
bool ChunkPosition::operator==(const ChunkPosition& pos) const {
    if (x == pos.getX() && y == pos.getY()) {
        return true;
    }
    
    return false;
}