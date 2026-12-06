#pragma once

namespace WorldConstants {
    inline constexpr int WORLD_SIZE = 16384;
    inline constexpr int WORLD_MIN = -8192;
    inline constexpr int WORLD_MAX = 8192;
    inline constexpr int CHUNK_SIZE = 64;
    inline constexpr int CHUNKS_PER_AXIS = WORLD_SIZE / CHUNK_SIZE;
    inline constexpr int TOTAL_CHUNKS = CHUNKS_PER_AXIS * CHUNKS_PER_AXIS;
    inline constexpr int CHUNK_LOAD_RADIUS = 1;
}