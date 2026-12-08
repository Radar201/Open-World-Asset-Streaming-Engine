#pragma once
#include "chunk.hpp"
#include "worldposition.hpp"

class World {
    private:
        Chunk* loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH][WorldConstants::ACTIVE_REGION_WIDTH];
    public:
        World();

        Chunk* getLoadedChunk(int a, int b);

        WorldPosition Chunk2WorldOrigin(const ChunkPosition& chunkPos) const;
        ChunkPosition World2Chunk(const WorldPosition& worldPos) const;
};