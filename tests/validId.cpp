#include <iostream>
#include <cstdlib>
#include "world.hpp"

int main() {
    World world;

    int validation = 0;
    int fail = 0;

    for (int i = 0; i < WorldConstants::CHUNKS_PER_AXIS; i++) {
        for (int j = 0; j < WorldConstants::CHUNKS_PER_AXIS; j++) {
            Chunk test(ChunkPosition(i, j));
            int id = j * WorldConstants::CHUNKS_PER_AXIS + i;

            if (id == test.getID()) {
                validation++;
            }
            else {
                std::cout << "Validation failed for Chunk at (" << i << ", " << j << ")\n";
                fail++;   
            }
        }
    }

    std::cout << "Chunk ID Validation:\n" 
              << "Validation Passed: " << validation << " out of " << WorldConstants::TOTAL_CHUNKS << std::endl
              << "Failed: " << fail << "\n";

    if (fail > 0) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}