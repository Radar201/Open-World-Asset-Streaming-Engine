#pragma once
#include <iostream>
#include "chunkposition.hpp"

class Chunk {
    private:
        const int id;
        ChunkPosition position;
    public:
        Chunk(int ID);

        int getID() const;
        ChunkPosition getPos() const;

        ~Chunk();
};