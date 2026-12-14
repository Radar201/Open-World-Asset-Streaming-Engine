#pragma once

namespace WorldConstants {
    /**
     * @brief Constants related to the world and it's structure as well as the chunk system's constants.
     */
    inline constexpr int WORLD_SIZE = 16384;
    inline constexpr int WORLD_MIN = -WORLD_SIZE / 2;
    inline constexpr int WORLD_MAX = WORLD_SIZE / 2;
    inline constexpr int CHUNK_SIZE = 64;
    inline constexpr int CHUNKS_PER_AXIS = WORLD_SIZE / CHUNK_SIZE;
    inline constexpr int TOTAL_CHUNKS = CHUNKS_PER_AXIS * CHUNKS_PER_AXIS;
    inline constexpr int CHUNK_LOAD_RADIUS = 1;
    inline constexpr int ACTIVE_REGION_WIDTH = (2 * CHUNK_LOAD_RADIUS) + 1;

    /**
     * @brief Constants related to the player and its movement within the world.
     */
    inline constexpr int PLAYER_SPEED = 1;

    /**
     * @brief Compile-time assertions to ensure the constants are valid and consistent.
     * These assertions will cause a compilation error if any of the conditions are not met.
     */
    static_assert(WORLD_SIZE > 0, "World size must be positive");
    static_assert(CHUNK_SIZE > 0, "Chunk size must be positive");
    static_assert(WORLD_SIZE % 2 == 0, "World size must be even");
    static_assert(WORLD_SIZE % CHUNK_SIZE == 0, "World size must be divisible by Chunk size");
    static_assert(CHUNK_LOAD_RADIUS >= 1, "Chunk load radius must be at least 1");
    static_assert(0 < PLAYER_SPEED && PLAYER_SPEED < CHUNK_SIZE, "Player must not be fast enough to move a whole Chunk's width in 1 movement");
}