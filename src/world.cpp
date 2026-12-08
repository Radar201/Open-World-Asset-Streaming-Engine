#include "world.hpp"
#include <stdexcept>

// Constructor
World::World() : loadedChunks{} {}

// Getters
Chunk* World::getLoadedChunk(int a, int b) {
    if (a < 0 || a >= WorldConstants::ACTIVE_REGION_WIDTH || b < 0 || b >= WorldConstants::ACTIVE_REGION_WIDTH) {
        return nullptr;
    }
    return loadedChunks[a][b];
}

// Converstion between World and Chunk Classes
WorldPosition World::Chunk2WorldOrigin(const ChunkPosition& chunkPos) const {
    int x = chunkPos.getX() * WorldConstants::CHUNK_SIZE + WorldConstants::WORLD_MIN;
    int y = chunkPos.getY() * WorldConstants::CHUNK_SIZE + WorldConstants::WORLD_MIN;

    return WorldPosition(x, y);
}

ChunkPosition World::World2Chunk(const WorldPosition& worldPos) const {       
    int x = (worldPos.getX() - WorldConstants::WORLD_MIN) / WorldConstants::CHUNK_SIZE;
    int y = (worldPos.getY() - WorldConstants::WORLD_MIN) / WorldConstants::CHUNK_SIZE;
    
    return ChunkPosition(x, y);
    
}