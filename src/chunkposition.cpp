#include "chunkposition.hpp"

using namespace WorldConstants;

ChunkPosition::ChunkPosition() : x(CHUNKS_PER_AXIS / 2), y(CHUNKS_PER_AXIS / 2) {}

ChunkPosition::ChunkPosition(const ChunkPosition& pos) : x(pos.x), y(pos.y) {}

ChunkPosition::ChunkPosition(int x, int y) : x(x), y(y) {}