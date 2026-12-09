#include "worldconstants.hpp"
#include "chunk.hpp"

// Constructor
Chunk::Chunk(const ChunkPosition& pos) : id(pos.getY() * WorldConstants::CHUNKS_PER_AXIS + pos.getX()), position(pos) {}

// Getters
int Chunk::getID() const { return id; }

ChunkPosition Chunk::getPos() const { return position; }