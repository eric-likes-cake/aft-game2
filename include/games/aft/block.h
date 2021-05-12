#include <array>
#include <vector>
#include <random>

#ifndef BLOCK_H_DEFINED
#define BLOCK_H_DEFINED

namespace EGC2::Aft {
    
    enum BlockColor {
        white,
        green1, green2, green3,
        blue1, blue2, blue3,
        red1, red2, red3,
        none
    };

    struct GridCoordinate {
        double x;
        double y;
        GridCoordinate() { x = 0, y = 0; };
        GridCoordinate(double x, double y) : x(x), y(y) {};
    };

    using Plot = std::vector<GridCoordinate>;

    class Block {
        
        static std::array<Block, 7> blocks;
        static std::random_device rd;
        static std::mt19937 eng;
        static std::uniform_int_distribution<> next_random_number;
        
    public:
        BlockColor color;
        Plot plot;
        GridCoordinate center;

        Block();
        Block(BlockColor color, Plot plot, GridCoordinate center);
        static Block GetNextBlock();
        Block Rotated();
        Block Translated(int x, int y);
    };
}

#endif
