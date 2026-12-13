#include <iostream>
#include <cstdlib>
#include "world.hpp"

int main() {
    World world;

    int validation = 0;
    int fail = 0;

    Chunk TL(ChunkPosition(0, 0));
    Chunk TR(ChunkPosition(WorldConstants::CHUNKS_PER_AXIS - 1, 0));
    Chunk BL(ChunkPosition(0, WorldConstants::CHUNKS_PER_AXIS - 1));
    Chunk BR(ChunkPosition(WorldConstants::CHUNKS_PER_AXIS - 1, WorldConstants::CHUNKS_PER_AXIS - 1));

    // Top Left
    if (world.borderChunk(TL)) {
        validation++;
    }
    else {
        fail++;
    }

    // Top Right
    if (world.borderChunk(TR)) {
        validation++;
    }
    else {
        fail++;
    }

    // Bottom Left
    if(world.borderChunk(BL)) {
        validation++;
    }
    else {
        fail++;
    }

    // Bottom Right
    if(world.borderChunk(BR)) {
        validation++;
    }
    else {
        fail++;
    }

    std::cout << "CORNER CHUNKS CHECKS:\n" 
              << "1. Border Check:\n"
              << "Validation Passed: " << validation << " out of 4\n"
              << "Failed: " << fail << "\n"
              << std::endl;

    // Reseting Validation and Fail for next Verification Test
    validation, fail = 0;

    std::array<Chunk, 4> corners = {TL, TR, BL, BR};
    
    for (int i = 0; i < 4; i++) {
        
    }

    std::cout << "2. Mapping verification:\n"
              << "Validation Passed: " << validation << " out of 4\n"
              << "Failed: " << fail << "\n";

    if (fail > 0) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}