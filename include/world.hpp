#pragma once
#include <memory>
#include <array>
#include <cstddef>
#include "worldconstants.hpp"
#include "chunk.hpp"
#include "chunkposition.hpp"
#include "worldposition.hpp"
#include "player.hpp"
class World {
    private:
        Player player;
        std::array<std::array<std::unique_ptr<Chunk>, WorldConstants::ACTIVE_REGION_WIDTH>, WorldConstants::ACTIVE_REGION_WIDTH> loadedChunks;
        
        void up();
        void down();
        void right();
        void left();
    public:
        World();
        World(const Player& p);
        World(const WorldPosition& lastPos);

        std::unique_ptr<Chunk> getLoadedChunk(int a, int b);
        Player& getPlayer();

        WorldPosition Chunk2WorldOrigin(const ChunkPosition& chunkPos) const;
        ChunkPosition World2Chunk(const WorldPosition& worldPos) const;

        bool borderChunk(const Chunk& chunk);

        void move(char input);
};