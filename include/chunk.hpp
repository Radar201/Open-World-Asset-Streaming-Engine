#pragma once
#include "chunkposition.hpp"

class Chunk {
    private:
        int id;
        ChunkPosition position;
    public:
        explicit Chunk(const ChunkPosition& pos);

        int getID() const;
        ChunkPosition getPos() const;
};