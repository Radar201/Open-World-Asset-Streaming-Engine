#include "worldconstants.hpp"
#include "chunk.hpp"

/**
 * @brief Constructor that initializes the Chunk with a specified position.
 * @param pos The position of the Chunk.
 */
Chunk::Chunk(const ChunkPosition& pos) : id(pos.getY() * WorldConstants::CHUNKS_PER_AXIS + pos.getX()), position(pos) {}

/**
 * @brief Returns the ID of the Chunk.
 * @return The ID.
 */
int Chunk::getID() const { return id; }

/**
 * @brief Returns the position of the Chunk.
 * @return The position.
 */
ChunkPosition Chunk::getPos() const { return position; }