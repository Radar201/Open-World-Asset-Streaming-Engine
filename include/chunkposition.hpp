#pragma once
#include <iostream>
#include "worldposition.hpp"

struct ChunkPosition {
    int X;
    int Y;

    ChunkPosition();
    ChunkPosition(int X, int Y);
};