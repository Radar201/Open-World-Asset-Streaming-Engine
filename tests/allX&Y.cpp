#include <iostream>
#include <cstdlib>
#include "world.hpp"
#include <vector>

int main() {
    World world;

    int validation = 0;
    int fail = 0;
    std::vector<Chunk> positions;

    for (int i = WorldConstants::WORLD_MIN; i < WorldConstants::WORLD_MAX; i++) {
        for (int j = WorldConstants::WORLD_MIN; j < WorldConstants::WORLD_MAX; j++) {
            WorldPosition pos(i, j);
            Chunk C(world.World2Chunk(pos));

            if (i % 64 == 0 || j % 64 == 0) {
                positions.push_back(C);
            }
            else 




            if () {
                std::cout << "Validation failed for Chunk at (" << i << ", " << j << ")\n";
                fail++;   
            }
            else {
                validation++;
            }
        }
    }

    std::cout << "Round Trip Testing:\n" 
              << "Validation Passed: " << validation << " out of " << WorldConstants::TOTAL_CHUNKS << std::endl
              << "Failed: " << fail << "\n";

    if (fail > 0) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}