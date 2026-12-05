#include "chunk.hpp"

Chunk::Chunk() : id(-1), max(0, 0), min(0, 0) {}

Chunk::Chunk(int ID) : id(ID) {
    max = ChunkPosition((Chunk::id + 1) * 64 - 1, (Chunk::id + 1) * 64 - 1);
    min = ChunkPosition((Chunk::id) * 64, (Chunk::id) * 64);
}

ChunkPosition Chunk::getMax() const {
    return max;
}

ChunkPosition Chunk::getMin() const {
    return min;
}