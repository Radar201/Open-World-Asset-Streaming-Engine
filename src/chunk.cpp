#include "chunk.hpp"

// Constructor
// Chunk::Chunk(int ID) : id(ID) {}

// Getters
int Chunk::getID() const { return id; }

ChunkPosition Chunk::getPos() const { return position; }

Chunk::~Chunk() {}