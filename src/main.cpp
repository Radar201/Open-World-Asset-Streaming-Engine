#include <iostream>
#include "world.hpp"

int main() {
    std::cout << "Open World Asset Streaming Engine\n"
              << "Version 0.1.0\n"
              << "Engine initialized successfully.\n";
    
    World world;

    int validation = 0;
    int fail = 0;

    for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            ChunkPosition pos(i, j);
            Chunk chunk(pos);
            WorldPosition P = world.Chunk2WorldOrigin(chunk.getPos());

            if (chunk.getPos().getX() != world.World2Chunk(P).getX() || chunk.getPos().getY() != world.World2Chunk(P).getY()) {
                std::cout << "Validation failed for Chunk at (" << chunk.getPos().getX() << ", " << chunk.getPos().getY() << ")\n";
                fail++;   
            }
            else {
                validation++;
            }
        }
    }

    std::cout << "Validation Passed: " << validation << " out of " << (WorldConstants::ACTIVE_REGION_WIDTH * WorldConstants::ACTIVE_REGION_WIDTH) << std::endl
              << "Failed: " << fail << "\n";

    return 0;
}