#include "worldconstants.hpp"
#include "chunkposition.hpp"
#include <stdexcept>

// Constructors
ChunkPosition::ChunkPosition() : x((WorldConstants::CHUNKS_PER_AXIS - 1) / 2), y((WorldConstants::CHUNKS_PER_AXIS - 1) / 2) {}

ChunkPosition::ChunkPosition(int x, int y) : x(x), y(y) {
    if (0 > x || x >= WorldConstants::CHUNKS_PER_AXIS || 0 > y || y >= WorldConstants::CHUNKS_PER_AXIS) {
        throw std::out_of_range("Chunk coordinates are not within range");
    }
}

// Getters
int ChunkPosition::getX() const { return x; }

int ChunkPosition::getY() const { return y; }

// Comparitor
bool ChunkPosition::operator==(const ChunkPosition& pos) const {
    if (x == pos.getX() && y == pos.getY()) {
        return true;
    }
    
    return false;
}