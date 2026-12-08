#pragma once
#include "worldconstants.hpp"

class ChunkPosition {
    private:
        int x;
        int y;
    public:
        ChunkPosition();
        explicit ChunkPosition(int x, int y);

        int getX() const;
        int getY() const;
};