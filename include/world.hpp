#pragma once
#include <iostream>
#include <optional>
#include "chunk.hpp"
#include "worldposition.hpp"
#include "worldconstants.hpp"

class World {
    private:
        Chunk* loadedChunks[3][3];
    public:
        World();

        Chunk* getLoadedChunk(int a, int b);

        bool validWorld(const WorldPosition* worldPos) const;
        bool validChunkPos(const ChunkPosition& chunkPos) const;
        bool validChunk(const Chunk* chunk) const;

        std::optional<WorldPosition> Chunk2WorldOrigin(const ChunkPosition& chunkPos);
        std::optional<ChunkPosition> World2Chunk(const WorldPosition* worldPos);
};