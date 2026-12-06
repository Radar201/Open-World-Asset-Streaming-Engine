#include "world.hpp"

using namespace WorldConstants;

// Constructor
World::World() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            loadedChunks[i][j] = nullptr;
        }
    }
}

// Getters
Chunk* World::getLoadedChunk(int a, int b) {
    if (a < 0 || a >= 3 || b < 0 || b >= 3) {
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

bool World::validChunkPos(const ChunkPosition* chunkPos) const {
    if (chunkPos == nullptr || chunkPos->X < 0 || chunkPos->X >= CHUNKS_PER_AXIS || chunkPos->Y < 0 || chunkPos->Y >= CHUNKS_PER_AXIS) {
        return false;
    }
    return true;
}

bool World::validChunk(const Chunk* chunk) const {
    if (chunk == nullptr) { return false; }
    else if (!validChunkPos(&chunk->getPos())) { return false; }
    else { return true; }
}

// Converstion between World and Chunk Structs
std::optional<WorldPosition> World::Chunk2WorldOrigin(const ChunkPosition* chunkPos) {
    if (!validChunkPos(chunkPos)) {
        return std::nullopt;
    }
    else {
        int x = chunkPos->X * 64 - 8192;
        int y = chunkPos->Y * 64 - 8192;
    
        return WorldPosition(x, y);
    }
}

std::optional<ChunkPosition> World::World2Chunk(const WorldPosition* worldPos) {
    if (!validWorld(worldPos)) {
        return std::nullopt;
    }
    else {
        int X = (worldPos->x + 8192) / 64;
        int Y = (worldPos->y + 8192) / 64;
        return ChunkPosition(X, Y);
    }
}