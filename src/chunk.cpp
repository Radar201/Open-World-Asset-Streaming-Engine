#include "chunk.hpp"

using namespace WorldConstants;

// Constructor
explicit Chunk::Chunk(const ChunkPosition& pos) : id(pos.getY() * CHUNKS_PER_AXIS + pos.getX()), position(pos) {}

// Getters
int Chunk::getID() const { return id; }

ChunkPosition Chunk::getPos() const { return position; }