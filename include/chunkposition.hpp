#pragma once

class ChunkPosition {
    private:
        int x;
        int y;
    public:
        ChunkPosition();
        explicit ChunkPosition(int x, int y);

        int getX() const;
        int getY() const;

        bool operator==(const ChunkPosition& pos) const;
};