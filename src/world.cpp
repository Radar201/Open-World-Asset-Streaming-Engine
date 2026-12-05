#include "world.hpp"

// Constructor
World::World() : maxCoordinate(8192), minCoordinate(-8192) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            loadedChunks[i][j] = nullptr;
        }
    }
}

// Getters
int World::getMax() const {
    return maxCoordinate;
}

int World::getMin() const {
    return minCoordinate;
}

Chunk* World::getLoadedChunk(int a, int b) {
    if (a < 0 || a >= 3 || b < 0 || b >= 3) {
        return nullptr;
    }
    return loadedChunks[a][b];
}

// Validity checks
bool World::validWorld(WorldPosition* worldPos) {
    if (worldPos->x < minCoordinate || worldPos->x > maxCoordinate ||
        worldPos->y < minCoordinate || worldPos->y > maxCoordinate ||
        worldPos == nullptr) {
        return false;
    }
    return true;
}

bool World::validChunk(ChunkPosition* chunkPos) {
    Chunk* current = loadedChunks[1][1];
    if (current == nullptr) {
        return false;
    }
    else if (chunkPos->x < current->getMin().x || chunkPos->x > current->getMax().x ||
             chunkPos->y < current->getMin().y || chunkPos->y > current->getMax().y ||
             chunkPos == nullptr) {
        return false;
    }
    return true;
}

// Converstion between World and Chunk Structs
WorldPosition World::Chunk2World(ChunkPosition* chunkPos) {
    return WorldPosition(chunkPos->x, chunkPos->y);
}

ChunkPosition World::World2Chunk(WorldPosition* worldPos) {
    return ChunkPosition(worldPos->x, worldPos->y);
}