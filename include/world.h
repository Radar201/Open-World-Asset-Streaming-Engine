#include <iostream>
#include "chunk.h"
#include "player.h"

class World {
    private:
        const int maxCoordinate;
        const int minCoordinate;
        Chunk* loadedChunks[3][3];
    public:
        World();

        int getMax();
        int getMin();
        Chunk* getLoadedChunk(int a, int b);

        bool validWorld(Player* player);
        bool validChunk(Chunk* chunk);

        int getChunkX();
        int getChunkY();
};