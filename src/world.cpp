#include "world.hpp"
#include <memory>
#include <utility>
#include <stdexcept>

/*
 * Default constructor that creates and loads the world with the player in the center of the world.
 * This has 2 cases where the number of Chunks per axis is even or odd,
 * the loading indexing is different for each case.
 */
 World::World() : player() {
    int n = ((WorldConstants::CHUNKS_PER_AXIS) / 2) - (WorldConstants::CHUNK_LOAD_RADIUS);
    if (WorldConstants::CHUNKS_PER_AXIS % 2 == 0) {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {            
                loadedChunks[i][j] = std::make_unique<Chunk>(ChunkPosition(n + i, n + j - 1));
            }
        }
    }
    else {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {            
                loadedChunks[i][j] = std::make_unique<Chunk>(ChunkPosition(n + i, n + j));
            }
        }
    }
    
}

/* 
 * Constructor that creates and loads the world based the loaded player.
 * This is to resemble the state of the world when the player was last saved.
 */
World::World(const Player& p) : player(p) {
    int x = World2Chunk(p.getPosition()).getX();
    int y = World2Chunk(p.getPosition()).getY();
    for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            if (x - WorldConstants::CHUNK_LOAD_RADIUS + i < 0 || x - WorldConstants::CHUNK_LOAD_RADIUS + i >= WorldConstants::CHUNKS_PER_AXIS || y - WorldConstants::CHUNK_LOAD_RADIUS + j < 0 || y - WorldConstants::CHUNK_LOAD_RADIUS + j >= WorldConstants::CHUNKS_PER_AXIS) {
                loadedChunks[i][j] = nullptr;
            }
            else {
                loadedChunks[i][j] = std::make_unique<Chunk>(ChunkPosition(x - WorldConstants::CHUNK_LOAD_RADIUS + i, y - WorldConstants::CHUNK_LOAD_RADIUS + j));
            }
        }
    }
}

/*
 * Constuctor that creates and loads the world and player based on a given WorldPosition.
 * This is another method to load the world based on a specific location or save state.
 */
World::World(const WorldPosition& lastPos) : player(lastPos) {
    int x = World2Chunk(lastPos).getX();
    int y = World2Chunk(lastPos).getY();
    for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            if (x - WorldConstants::CHUNK_LOAD_RADIUS + i < 0 || x - WorldConstants::CHUNK_LOAD_RADIUS + i >= WorldConstants::CHUNKS_PER_AXIS || y - WorldConstants::CHUNK_LOAD_RADIUS + j < 0 || y - WorldConstants::CHUNK_LOAD_RADIUS + j >= WorldConstants::CHUNKS_PER_AXIS) {
                loadedChunks[i][j] = nullptr;
            }
            else {
                loadedChunks[i][j] = std::make_unique<Chunk>(ChunkPosition(x - WorldConstants::CHUNK_LOAD_RADIUS + i, y - WorldConstants::CHUNK_LOAD_RADIUS + j));
            }
        }
    }
}

// Getters
const Chunk* World::getLoadedChunk(int a, int b) const {
    if (a < 0 || a >= WorldConstants::ACTIVE_REGION_WIDTH || b < 0 || b >= WorldConstants::ACTIVE_REGION_WIDTH) {
        return nullptr;
    }
    return loadedChunks[a][b].get();
}

/*
 * Player& World::getPlayer() { return player; }
 */

// Converstion between World and Chunk Classes
WorldPosition World::Chunk2WorldOrigin(const ChunkPosition& chunkPos) const {
    int x = chunkPos.getX() * WorldConstants::CHUNK_SIZE + WorldConstants::WORLD_MIN;
    int y = - chunkPos.getY() * WorldConstants::CHUNK_SIZE + WorldConstants::WORLD_MAX - 1;

    return WorldPosition(x, y);
}

ChunkPosition World::World2Chunk(const WorldPosition& worldPos) const {       
    int x = (worldPos.getX() - WorldConstants::WORLD_MIN) / WorldConstants::CHUNK_SIZE;
    int y = (WorldConstants::WORLD_MAX - worldPos.getY() - 1) / WorldConstants::CHUNK_SIZE;
    
    return ChunkPosition(x, y);
    
}

// Loading functions depending on the player's direction of movement
void World::up() {    
    const Chunk* top = loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH / 2][0].get();
    // Loop to move Chunks down a level
    for (int j = WorldConstants::ACTIVE_REGION_WIDTH - 1; j > 0; j--) {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            loadedChunks[i][j] = std::move(loadedChunks[i][j - 1]);
        }
    }
    if (top == nullptr || top->getPos().getY() == 0) {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            loadedChunks[i][0].reset();
        }
        return;
    }
    else {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            if (loadedChunks[i][1] == nullptr) {
                loadedChunks[i][0].reset();
            }
            else {
                ChunkPosition next = loadedChunks[i][1]->getPos();
                loadedChunks[i][0] = std::make_unique<Chunk>(ChunkPosition(next.getX(), next.getY() - 1));
            }
        }
    }
}

void World::down() {
    const Chunk* bottom = loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH / 2][WorldConstants::ACTIVE_REGION_WIDTH - 1].get();
    // Loop to move Chunks up a level
    for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH - 1; j++) {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            loadedChunks[i][j] = std::move(loadedChunks[i][j + 1]);
        }
    }
    if (bottom == nullptr || bottom->getPos().getY() == WorldConstants::CHUNKS_PER_AXIS - 1) {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 1].reset();
        }
        return;
    }
    else {
        for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH; i++) {
            if (loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 2] == nullptr) {
                loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 1].reset();
            }
            else {
                ChunkPosition next = loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 2]->getPos();
                loadedChunks[i][WorldConstants::ACTIVE_REGION_WIDTH - 1] = std::make_unique<Chunk>(ChunkPosition(next.getX(), next.getY() + 1));
            }
        }
    }
}

void World::right() {
    const Chunk* right = loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 1][WorldConstants::ACTIVE_REGION_WIDTH / 2].get();
    // Loop to move Chunks left a level
    for (int i = 0; i < WorldConstants::ACTIVE_REGION_WIDTH - 1; i++) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            loadedChunks[i][j] = std::move(loadedChunks[i + 1][j]);
        }
    }
    if (right == nullptr || right->getPos().getX() == WorldConstants::CHUNKS_PER_AXIS - 1) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 1][j].reset();
        }
        return;
    }
    else {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            if (loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 2][j] == nullptr) {
                loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 1][j].reset();
            }
            else {
                ChunkPosition next = loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 2][j]->getPos();
                loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH - 1][j] = std::make_unique<Chunk>(ChunkPosition(next.getX() + 1, next.getY()));
            }
        }
    }
}

void World::left() {
    const Chunk* left = loadedChunks[0][WorldConstants::ACTIVE_REGION_WIDTH / 2].get();
    // Loop to move Chunks right a level
    for (int i = WorldConstants::ACTIVE_REGION_WIDTH - 1; i > 0; i--) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            loadedChunks[i][j] = std::move(loadedChunks[i - 1][j]);
        }
    }
    if (left == nullptr || left->getPos().getX() == 0) {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            loadedChunks[0][j].reset();
        }
        return;
    }
    else {
        for (int j = 0; j < WorldConstants::ACTIVE_REGION_WIDTH; j++) {
            if (loadedChunks[1][j] == nullptr) {
                loadedChunks[0][j].reset();
            }
            else {
                ChunkPosition next = loadedChunks[1][j]->getPos();
                loadedChunks[0][j] = std::make_unique<Chunk>(ChunkPosition(next.getX() - 1, next.getY()));
            }
        }
    }
}

// Validity check for whether a chunk is on the boarder or not
bool World::borderChunk(const Chunk& chunk ) const {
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
        const Chunk* current = loadedChunks[WorldConstants::ACTIVE_REGION_WIDTH / 2][WorldConstants::ACTIVE_REGION_WIDTH / 2].get();
        if (World2Chunk(player.getPosition()) == current->getPos()) {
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
}