#pragma once
#include <iostream>
#include "worldconstants.hpp"

struct WorldPosition {
    private:
        int x;
        int y;
    public:
        explicit WorldPosition();
        explicit WorldPosition(int x, int y);

        int getX() const;
        int getY() const;
};