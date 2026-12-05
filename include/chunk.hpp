#pragma once
#include <iostream>
#include "chunkposition.hpp"

class Chunk {
    private:
        const int id;
        ChunkPosition max;
        ChunkPosition min;
    public:
        Chunk();
        Chunk(int ID);

        ChunkPosition getMax() const;
        ChunkPosition getMin() const;
};