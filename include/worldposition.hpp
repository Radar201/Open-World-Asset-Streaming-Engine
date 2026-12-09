#pragma once

class WorldPosition {
    private:
        int x;
        int y;
    public:
        WorldPosition();
        explicit WorldPosition(int x, int y);

        int getX() const;
        int getY() const;
};