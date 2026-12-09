#pragma once

namespace WorldConstants {
    // World Constants
    inline constexpr int WORLD_SIZE = 16384;
    inline constexpr int WORLD_MIN = -WORLD_SIZE / 2;
    inline constexpr int WORLD_MAX = WORLD_SIZE / 2;
    inline constexpr int CHUNK_SIZE = 64;
    inline constexpr int CHUNKS_PER_AXIS = WORLD_SIZE / CHUNK_SIZE;
    inline constexpr int TOTAL_CHUNKS = CHUNKS_PER_AXIS * CHUNKS_PER_AXIS;
    inline constexpr int CHUNK_LOAD_RADIUS = 1;
    inline constexpr int ACTIVE_REGION_WIDTH = (2 * CHUNK_LOAD_RADIUS) + 1;

    // Player Constants
    inline constexpr int PLAYER_SPEED = 1;

    // Compile-Time Validation
    static_assert(WORLD_SIZE > 0, "World size must be positive");
    static_assert(CHUNK_SIZE > 0, "Chunk size must be positive");
    static_assert(WORLD_SIZE % 2 == 0, "World size must be even");
    static_assert(WORLD_SIZE % CHUNK_SIZE == 0, "World size must be divisible by Chunk size");
    static_assert(CHUNK_LOAD_RADIUS >= 0, "Chunk load radius must be non-negative");
    static_assert(0 < PLAYER_SPEED && PLAYER_SPEED < CHUNK_SIZE, "Player must not be fast enough to move a whole Chunk's width in 1 movement");
}