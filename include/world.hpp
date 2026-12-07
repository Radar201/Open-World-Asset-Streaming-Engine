#pragma once
#include <iostream>
#include <optional>
#include "chunk.hpp"
#include "worldposition.hpp"
#include "worldconstants.hpp"

class World {
    private:
        Chunk* loadedChunks[ACTIVE_REGION_WIDTH][ACTIVE_REGION_WIDTH];
    public:
        World();

        Chunk* getLoadedChunk(int a, int b);

        std::optional<WorldPosition> Chunk2WorldOrigin(const ChunkPosition& chunkPos) const;
        std::optional<ChunkPosition> World2Chunk(const WorldPosition* worldPos) const;
};