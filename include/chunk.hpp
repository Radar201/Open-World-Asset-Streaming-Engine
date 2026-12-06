#pragma once
#include <iostream>
#include "chunkposition.hpp"
#include "worldconstants.hpp"

class Chunk {
    private:
        int id;
        ChunkPosition position;
    public:
        Chunk(int ID, const ChunkPosition& pos);
        Chunk(const ChunkPosition& pos);

        int getID() const;
        ChunkPosition getPos() const;
};