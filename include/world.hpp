#pragma once
#include <iostream>
#include "chunk.hpp"
#include "worldposition.hpp"
#include "chunkposition.hpp"

class World {
    private:
        const int maxCoordinate;
        const int minCoordinate;
        Chunk* loadedChunks[3][3];
    public:
        World();

        int getMax() const;
        int getMin() const;
        Chunk* getLoadedChunk(int a, int b);

        bool validWorld(WorldPosition* worldPos);
        bool validChunk(ChunkPosition* chunkPos);

        WorldPosition Chunk2World(ChunkPosition* chunkPos);
        ChunkPosition World2Chunk(WorldPosition* worldPos);
};