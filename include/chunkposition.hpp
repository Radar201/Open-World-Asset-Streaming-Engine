#pragma once
#include <iostream>
#include "worldconstants.hpp"

struct ChunkPosition {
    int x;
    int y;

    ChunkPosition();
    ChunkPosition(const ChunkPosition& pos);
    ChunkPosition(int x, int y);
};