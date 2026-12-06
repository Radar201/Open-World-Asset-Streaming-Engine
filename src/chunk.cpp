#include "chunk.hpp"

using namespace WorldConstants;

// Constructor
Chunk::Chunk(int ID, const ChunkPosition& pos) : id(ID), position(pos) {}

Chunk::Chunk(const ChunkPosition& pos) : position(pos) {
    id = (pos.y * CHUNKS_PER_AXIS) + pos.x;
}

// Getters
int Chunk::getID() const { return id; }

ChunkPosition Chunk::getPos() const { return position; }