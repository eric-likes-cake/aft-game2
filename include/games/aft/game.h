#include <vector>
#include <array>
#include <chrono>

#include "games/aft/block.h"

#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#define GRID_ROWS 20
#define GRID_COLUMNS 10

namespace EGC2::Aft {

    enum Level {
        easy,
        medium,
        hard,
        harder
    };

    enum TranslateDirection {
        up,
        down,
        left,
        right
    };

    using GridType = std::array<std::array<BlockColor, GRID_ROWS>, GRID_COLUMNS>;

    using Clock = std::chrono::high_resolution_clock;

    class Game {
    public:
        Level level;
    private:
        Block current_block;
        Block next_block;
        int score;
        GridType grid;
        Clock::time_point tick_start;
        bool game_over;
        
    public:
        Game();
        // have to delete the copy constructor so that we can get a reference
        // from the GameVariant in the State object
        Game(const Game&) = delete;
        void StartGame();
        void Tick();
        int GetScore();
        bool TranslateBlock(enum TranslateDirection);
        void RotateBlock();
        void Pause();
        void Resume();
        Block GetNextBlock();
        BlockColor GetColorAt(int x, int y);
        bool IsGameOver();
        std::string GetLevelName();
        Level GetLevel();
    private:
        bool PlotIsValid(Plot plot);
        void PlaceBlock();
        void ClearRow(int y);
        void RecomputeGrid(std::vector<int>);
        void IncreaseLevel();
        Clock::duration GetCurrentSpeed();
    };
}

#endif
