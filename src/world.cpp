#include "world.hpp"

using namespace WorldConstants;

// Constructor
World::World() {
    for (int i = 0; i < ACTIVE_REGION_WIDTH; i++) {
        for (int j = 0; j < ACTIVE_REGION_WIDTH; j++) {
            loadedChunks[i][j] = nullptr;
        }
    }
}

// Getters
Chunk* World::getLoadedChunk(int a, int b) {
    if (a < 0 || a >= ACTIVE_REGION_WIDTH || b < 0 || b >= ACTIVE_REGION_WIDTH) {
        return nullptr;
    }
    return loadedChunks[a][b];
}

// Validity checks
bool World::validWorld(const WorldPosition* worldPos) const {
    if (worldPos == nullptr || worldPos->x < WORLD_MIN || worldPos->x >= WORLD_MAX || worldPos->y < WORLD_MIN || worldPos->y >= WORLD_MAX) {
        return false;
    }
    return true;
}

bool World::validChunkPos(const ChunkPosition& chunkPos) const {
    if (chunkPos.x < 0 || chunkPos.x >= CHUNKS_PER_AXIS || chunkPos.y < 0 || chunkPos.y >= CHUNKS_PER_AXIS) {
        return false;
    }
    return true;
}

bool World::validChunk(const Chunk* chunk) const {
    if (chunk == nullptr) { return false; }
    else if (!validChunkPos(chunk->getPos())) { return false; }
    else { return true; }
}

// Converstion between World and Chunk Structs
std::optional<WorldPosition> World::Chunk2WorldOrigin(const ChunkPosition& chunkPos) {
    if (!validChunkPos(chunkPos)) {
        return std::nullopt;
    }
    else {
        int x = chunkPos.x * CHUNK_SIZE - WORLD_MAX;
        int y = chunkPos.y * CHUNK_SIZE - WORLD_MAX;
    
        return WorldPosition(x, y);
    }
}

std::optional<ChunkPosition> World::World2Chunk(const WorldPosition* worldPos) {
    if (!validWorld(worldPos)) {
        return std::nullopt;
    }
    else {
        int x = (worldPos->x + WORLD_MAX) / CHUNK_SIZE;
        int y = (worldPos->y + WORLD_MAX) / CHUNK_SIZE;
        return ChunkPosition(x, y);
    }
}