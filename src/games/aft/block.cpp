#include <random>

#include "games/aft/block.h"

using namespace EGC2::Aft;

std::array<Block, 7> Block::blocks = {
    Block(white, {GridCoordinate(3, 19), GridCoordinate(4, 19), GridCoordinate(5, 19), GridCoordinate(6, 19)}, GridCoordinate(4.5, 18.5)),
    Block(white, {GridCoordinate(4, 19), GridCoordinate(4, 18), GridCoordinate(5, 18), GridCoordinate(6, 18)}, GridCoordinate(5, 18)),
    Block(white, {GridCoordinate(4, 18), GridCoordinate(5, 18), GridCoordinate(6, 18), GridCoordinate(6, 19)}, GridCoordinate(5, 18)),
    Block(white, {GridCoordinate(4, 19), GridCoordinate(5, 19), GridCoordinate(4, 18), GridCoordinate(5, 18)}, GridCoordinate(4.5, 18.5)),
    Block(white, {GridCoordinate(5, 19), GridCoordinate(6, 19), GridCoordinate(4, 18), GridCoordinate(5, 18)}, GridCoordinate(5, 18)),
    Block(white, {GridCoordinate(5, 19), GridCoordinate(4, 18), GridCoordinate(5, 18), GridCoordinate(6, 18)}, GridCoordinate(5, 18)),
    Block(white, {GridCoordinate(4, 19), GridCoordinate(5, 19), GridCoordinate(5, 18), GridCoordinate(6, 18)}, GridCoordinate(5, 18)),
};

std::random_device Block::rd;
std::mt19937 Block::eng(rd());
std::uniform_int_distribution<> Block::next_random_number(0, 6);

Block::Block() {
    
}

Block::Block(BlockColor color, Plot plot, GridCoordinate center) : color(color), plot(plot), center(center)
{
    
}

Block Block::GetNextBlock() {
    
    int block_idx = next_random_number(eng);
    Block block = blocks[block_idx];
    switch (block_idx) {
        case 0:
            block.color = white;
            break;
        case 1:
        case 2:
            block.color = green1;
            break;
        case 3:
        case 4:
            block.color = green2;
            break;
        case 5:
        case 6:
            block.color = green3;
            break;
    }
    
    return block;
}

Block Block::Rotated() {
    
    Block rotated_block = *this;
    
    for (unsigned int i = 0; i < plot.size(); i++) {
        
        // translate to origin
        double centered_x = plot[i].x - center.x;
        double centered_y = plot[i].y - center.y;
        
        // do a 90 degree rotation
        rotated_block.plot[i].x = centered_y;
        rotated_block.plot[i].y = -centered_x;
        
        // translate it back
        rotated_block.plot[i].x += center.x;
        rotated_block.plot[i].y += center.y;
    }
    
    return rotated_block;
}

Block Block::Translated(int x, int y) {
    
    Block translated_block = *this;
    
    for (auto& it: translated_block.plot) {

        it.x += x;
        it.y += y;
    }
    
    translated_block.center.x += x;
    translated_block.center.y += y;
    
    return translated_block;
}
