#pragma once
#include "worldconstants.hpp"
#include "chunk.hpp"
#include "chunkposition.hpp"
#include "worldposition.hpp"
#include "player.hpp"

class World {
    private:
        Player player;
        Chunk* loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH][WorldConstants::ACTIVE_REGION_WIDTH];
    public:
        World();

        Chunk* getLoadedChunk(int a, int b);
        Player& getPlayer();

        WorldPosition Chunk2WorldOrigin(const ChunkPosition& chunkPos) const;
        ChunkPosition World2Chunk(const WorldPosition& worldPos) const;

        void up();
        void down();
        void right();
        void left();

        bool boarderChunk(const Chunk& chunk);

        void move(char input);
};