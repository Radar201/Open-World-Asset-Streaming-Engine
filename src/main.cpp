#include <iostream>
#include <cstdlib>
#include "world.hpp"

int main() {
    std::cout << "Open World Asset Streaming Engine\n"
              << "Version 0.1.0\n"
              << "Engine initialized successfully.\n";
    
    World world;

    int validation = 0;
    int fail = 0;

    for (int i = 0; i < WorldConstants::CHUNKS_PER_AXIS; i++) {
        for (int j = 0; j < WorldConstants::CHUNKS_PER_AXIS; j++) {
            ChunkPosition pos(i, j);
            WorldPosition W = world.Chunk2WorldOrigin(pos);
            ChunkPosition C = world.World2Chunk(W);
            
            int cX = C.getX();
            int cY = C.getY();

            if (cX != i || cY != j) {
                std::cout << "Validation failed for Chunk at (" << i << ", " << j << ")\n";
                fail++;   
            }
            else {
                validation++;
            }
        }
    }

    std::cout << "Round Trip Testing:\n" 
              << "Validation Passed: " << validation << " out of " << (WorldConstants::ACTIVE_REGION_WIDTH * WorldConstants::ACTIVE_REGION_WIDTH) << std::endl
              << "Failed: " << fail << "\n";

    if (fail > 0) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}