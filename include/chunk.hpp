#pragma once
#include <iostream>
#include "chunkposition.hpp"
#include "worldconstants.hpp"

class Chunk {
    private:
        int id;
        ChunkPosition position;
    public:
        explicit Chunk(const ChunkPosition& pos);

        int getID() const;
        ChunkPosition getPos() const;
};