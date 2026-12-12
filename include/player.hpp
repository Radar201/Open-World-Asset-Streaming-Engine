#pragma once
#include "worldposition.hpp"

class Player {
    private:
        WorldPosition position;

        bool moveX(int X);
        bool moveY(int Y);

        void setPosition(const WorldPosition& pos);
    public:
        Player();
        explicit Player(const Player& p);
        explicit Player(const WorldPosition& pos);
        
        WorldPosition getPosition() const;

        bool movement(char d);
};