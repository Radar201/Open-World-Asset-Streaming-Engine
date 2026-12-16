# Open World Asset Streaming Engine

A standalone C++20 systems programming project exploring how open-world games manage large environments under limited memory and real-time performance constraints.

The objective is to develop an engine that loads resources as they become relevant to the player, retains reusable data, and releases resources that are no longer needed. The project is being built incrementally, starting with spatial partitioning and progressing toward file-backed asset streaming, caching, concurrency, and performance benchmarking.

## Current status

**Version 0.1.0 — Spatial chunk management implemented; asset management in development.**

### Implemented features

- Configurable two-dimensional world partitioned into uniquely identified chunks.
- Coordinate conversion between Cartesian world positions and top-left-origin chunk indices.
- Validated player movement and chunk-boundary detection.
- Dynamic sliding-window chunk management that retains overlapping chunks during movement.
- World initialization and directional transitions at edges and corners.
- Exclusive chunk ownership using `std::unique_ptr`, RAII, and move semantics.
- Separate engine and validation development branches.

The current engine manages lightweight chunk objects, not actual game asset data. The main executable currently prints a startup message; an interactive demonstration is planned.

## Architecture

```text
World
├── Player
│   └── WorldPosition
└── Active chunk region
    └── std::array of std::unique_ptr<Chunk>
        ├── Chunk ID
        └── ChunkPosition
```

The player stores only world coordinates. The World converts the player's position into chunk coordinates and updates the active region only when the player enters a different chunk. During an adjacent interior transition, overlapping chunk objects are retained rather than reconstructed.

### Default world configuration

| Parameter | Value |
| --- | ---: |
| World dimensions | 16,384 × 16,384 units |
| Chunk dimensions | 64 × 64 units |
| Chunk grid | 256 × 256 |
| Total chunks | 65,536 |
| Active region | 3 × 3 chunks |
| Maximum resident chunk objects | 9 |

An adjacent cardinal transition in the interior retains six chunks and replaces three. At the world boundaries, slots outside the valid grid remain empty.

## Technical stack

- C++20
- CMake 3.20 or newer
- C++ standard library
- Git and GitHub

## Building the project

A C++20-compatible compiler and CMake are required. From the repository root:

```sh
cmake -S . -B build
cmake --build build --config Debug
```

On Windows with a Visual Studio generator, run:

```powershell
.\build\Debug\OpenWorldAssetStreamingEngine.exe
```

For single-configuration generators, the executable is typically in `build/` rather than `build/Debug/`.

## Validation

The `Test-Implementations` branch has been fully implemented for all possible valid and invalid testing for Version 0.1.0 for the world and chunk spacial and movement system of the player as well as the loading and unloading of the chunks.

## Development roadmap

| Milestone | Status |
| --- | --- |
| Spatial partitioning and chunk lifecycle management | Implemented |
| Automated validation | In development |
| Asset metadata and registry | In development |
| Synchronous file-backed asset streaming | Planned |
| Memory budgeting and resource caching | Planned |
| Two-dimensional circular buffer optimization | Planned |
| Asynchronous streaming and task scheduling | Planned |
| Predictive asset prefetching | Planned |
| Interactive visualization | Planned |
| Performance profiling and comparative benchmarks | Planned |

The original sliding-window implementation will serve as a baseline for evaluating a circular-buffer alternative before asynchronous streaming is introduced.

## Engineering goals

The project emphasizes explicit resource ownership, predictable object lifetimes, clear separation of responsibilities, and measurable performance. Future optimization decisions will be evaluated using repeatable workloads and benchmarks rather than assumptions alone.
