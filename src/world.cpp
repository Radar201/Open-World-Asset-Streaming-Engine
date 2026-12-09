#include "world.hpp"
#include <stdexcept>

// Constructor
World::World() : loadedChunks{}, player() {}

// Getters
Chunk* World::getLoadedChunk(int a, int b) {
    if (a < 0 || a >= WorldConstants::ACTIVE_REGION_WIDTH || b < 0 || b >= WorldConstants::ACTIVE_REGION_WIDTH) {
        return nullptr;
    }
    return loadedChunks[a][b];
}

Player& World::getPlayer() { return player; }

// Converstion between World and Chunk Classes
WorldPosition World::Chunk2WorldOrigin(const ChunkPosition& chunkPos) const {
    int x = chunkPos.getX() * WorldConstants::CHUNK_SIZE + WorldConstants::WORLD_MIN;
    int y = chunkPos.getY() * WorldConstants::CHUNK_SIZE + WorldConstants::WORLD_MIN;

    return WorldPosition(x, y);
}

ChunkPosition World::World2Chunk(const WorldPosition& worldPos) const {       
    int x = (worldPos.getX() - WorldConstants::WORLD_MIN) / WorldConstants::CHUNK_SIZE;
    int y = (worldPos.getY() - WorldConstants::WORLD_MIN) / WorldConstants::CHUNK_SIZE;
    
    return ChunkPosition(x, y);
    
}

// Loading functions depending on the player's direction of movement
void World::up() {    
    Chunk* top = loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH / 2][0];
    // Loop to move Chunks down a level
    for (int j = WorldConstants::ACTIVE_REGION_WIDTH - 1; j > 0; j--) {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            loadedChunks[i][j] = loadedChunks[i][j - 1];
        }
    }
    if (top == nullptr || borderChunk(*top)) {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            loadedChunks[i][0] = nullptr;
        }
        return;
    }
    else {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            if (loadedChunks[i][1] == nullptr) {
                loadedChunks[i][0] = nullptr;
            }
            else {
                ChunkPosition next = loadedChunks[i][1]->getPos();
                delete loadedChunks[i][0];
                loadedChunks[i][0] = new Chunk(ChunkPosition(next.getX(), next.getY() - 1));
            }
        }
    }
}

void World::down() {
    Chunk* bottom = loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH / 2][WorldConstants::ACTIVE_REGION_WIDTH];
    // Loop to move Chunks up a level
    for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH - 1; j++) {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            loadedChunks[i][j] = loadedChunks[i][j + 1];
        }
    }
    if (bottom == nullptr || borderChunk(*bottom)) {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 1] = nullptr;
        }
        return;
    }
    else {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            if (loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 2] == nullptr) {
                loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 1] = nullptr;
            }
            else {
                ChunkPosition next = loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 2]->getPos();
                delete loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 1];
                loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 1] = new Chunk(ChunkPosition(next.getX(), next.getY() + 1));
            }
        }
    }
}

void World::right() {
    Chunk* right = loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH][WorldConstants::ACTIVE_REGION_WIDTH / 2];
    // Loop to move Chunks left a level
    for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH - 1; i++) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            loadedChunks[i][j] = loadedChunks[i + 1][j];
        }
    }
    if (right == nullptr || borderChunk(*right)) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 1][j] = nullptr;
        }
        return;
    }
    else {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            if (loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 2][j] == nullptr) {
                loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 1][j] = nullptr;
            }
            else {
                ChunkPosition next = loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 2][j]->getPos();
                delete loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 1][j];
                loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 1][j] = new Chunk(ChunkPosition(next.getX() + 1, next.getY()));
            }
        }
    }
}

void World::left() {
    Chunk* left = loadedChunks[0][WorldConstants::ACTIVE_REGION_WIDTH / 2];
    // Loop to move Chunks right a level
    for (int i = WorldConstants::ACTIVE_REGION_WIDTH - 1; i > 0; i--) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            loadedChunks[i][j] = loadedChunks[i - 1][j];
        }
    }
    if (left == nullptr || borderChunk(*left)) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            loadedChunks[0][j] = nullptr;
        }
        return;
    }
    else {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            if (loadedChunks[1][j] == nullptr) {
                loadedChunks[0][j] = nullptr;
            }
            else {
                ChunkPosition next = loadedChunks[1][j]->getPos();
                delete loadedChunks[0][j];
                loadedChunks[0][j] = new Chunk(ChunkPosition(next.getX() - 1, next.getY()));
            }
        }
    }
}

// Validity check for whether a chunk is on the boarder or not
bool World::borderChunk(const Chunk& chunk ) {
    int x = chunk.getPos().getX();
    int y = chunk.getPos().getY();

    if (x == 0 || y == 0 || x == WorldConstants::CHUNKS_PER_AXIS - 1 || y == WorldConstants::CHUNKS_PER_AXIS - 1) {
        return true;
    }
    return false;
}

// Movement function for player based on direction by input from user
void World::move(char input) {
    if (player.movement(input)) {
        Chunk current = *loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH / 2][WorldConstants::ACTIVE_REGION_WIDTH / 2];
        if (World2Chunk(player.getPosition()) == current.getPos()) {
            return;
        }
        else {
            switch (input) {
                case 'w':
                    up();
                    break;
                case 's':
                    down();
                    break;
                case 'd':
                    right();
                    break;
                case 'a':
                    left();
                    break;
            }
        }
    }
    // If the player is at the edge of the world, throw an exception
    else {
        throw (std::invalid_argument("Player is at the edge of the world"));
    }
}