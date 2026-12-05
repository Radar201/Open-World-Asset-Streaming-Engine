#include <iostream>

class Player {
    private:
        int x;
        int y;
    public:
        Player();
        Player(int x, int y);

        int getx();
        int gety();
};