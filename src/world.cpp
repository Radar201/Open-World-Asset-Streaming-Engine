#include "world.hpp"

using namespace WorldConstants;

// Constructor
World::World() : loadedChunks{} {}

// Getters
Chunk* World::getLoadedChunk(int a, int b) {
    if (a < 0 || a >= ACTIVE_REGION_WIDTH || b < 0 || b >= ACTIVE_REGION_WIDTH) {
        return nullptr;
    }
    return loadedChunks[a][b];
}

// Converstion between World and Chunk Structs
std::optional<WorldPosition> World::Chunk2WorldOrigin(const ChunkPosition& chunkPos) const {
    int x = chunkPos.getX() * CHUNK_SIZE + WORLD_MIN;
    int y = chunkPos.getY() * CHUNK_SIZE + WORLD_MIN;
    try {
        return WorldPosition(x, y);
    }
    catch (const std::out_of_range& error) {
        return std::nullopt;
    }
}

std::optional<ChunkPosition> World::World2Chunk(const WorldPosition* worldPos) const {   
    int x = (worldPos->getX() - WORLD_MIN) / CHUNK_SIZE;
    int y = (worldPos->getY() - WORLD_MIN) / CHUNK_SIZE;
    try {
        return ChunkPosition(x, y);
    }
    catch (const std::out_of_range& error) {
        return std::nullopt;
    }
}