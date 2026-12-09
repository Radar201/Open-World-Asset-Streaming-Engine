#pragma once
#include "worldposition.hpp"

class Player {
    private:
        WorldPosition position;
    public:
        Player();
        explicit Player(const WorldPosition& pos);
        
        WorldPosition getPosition() const;

        bool moveX(int X);
        bool moveY(int Y);
        bool movement(char d);
};