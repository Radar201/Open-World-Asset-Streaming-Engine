#pragma once
#include <iostream>
#include "WorldPosition.hpp"

struct ChunkPosition : public WorldPosition {
    ChunkPosition();
    ChunkPosition(int X, int Y);
};