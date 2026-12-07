#pragma once
#include <iostream>
#include "worldconstants.hpp"

class ChunkPosition {
    private:
        int x;
        int y;
    public:
        explicit ChunkPosition();
        explicit ChunkPosition(int x, int y);

        int getX() const;
        int getY() const;
};