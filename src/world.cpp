#include "world.h"

// Constructor
World::World() : maxCoordinate(8192), minCoordinate(-8192) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            loadedChunks[i][j] = nullptr;
        }
    }
}

// Getters
int World::getMax() {
    return maxCoordinate;
}

int World::getMin() {
    return minCoordinate;
}

Chunk* World::getLoadedChunk(int a, int b) {
    if (a < 0 || a >= 3 || b < 0 || b >= 3) {
        return nullptr;
    }
    return loadedChunks[a][b];
}

// Validity checks
bool World::validWorld(Player* player) {
    int x = player->getx();
    int y = player->gety();
    return (x >= minCoordinate && x < maxCoordinate && y >= minCoordinate && y < maxCoordinate);
}

bool World::validChunk(Chunk* chunk) {
    if (chunk == nullptr) {
        return false;
    }
    int X = chunk->getX();
    int Y = chunk->getY();
}

// Get chunk coordinates
int World::getChunkX() {
    return loadedChunks[2][2]->getX();
}
int World::getChunkY() {
    return loadedChunks[2][2]->getY();
}