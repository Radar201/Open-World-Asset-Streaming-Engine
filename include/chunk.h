#include <iostream>

class Chunk {
    private:
        const int id;
        const int max = 64;
        const int min = 0;
        int X;
        int Y;
    public:
        Chunk(int ID);

        int getX();
        int getY();
};