#include <vector>
#include <chrono>
#include <algorithm>
#include <stdexcept>

#include "games/aft/block.h"
#include "games/aft/game.h"

using namespace std::chrono_literals;
using namespace EGC2::Aft;

Game::Game() {
    
    for (int x = 0; x < GRID_COLUMNS; x++) {
        for (int y = 0; y < GRID_ROWS; y++) {
            grid[x][y] = none;
        }
    }
    level = easy;
    score = 0;
    game_over = false;
}

void Game::StartGame() {
    
    for (int x = 0; x < GRID_COLUMNS; x++) {
        for (int y = 0; y < GRID_ROWS; y++) {
            grid[x][y] = none;
        }
    }
    score = 0;
    game_over = false;

    current_block = Block::GetNextBlock();
    next_block = Block::GetNextBlock();
    tick_start = Clock::now();
}

void Game::Tick() {
    
    static int score_milestone = 100;
    Clock::time_point now = Clock::now();
    Clock::duration elapsed_time = now - tick_start;
    
    if (!PlotIsValid(current_block.plot)) {
        game_over = true;
        return;
    }
    
    if (elapsed_time < GetCurrentSpeed()) {
        return;
    }
    
    if (!TranslateBlock(down)) {
        PlaceBlock();
        current_block = next_block;
        next_block = Block::GetNextBlock();
    }
    
    tick_start = Clock::now();
    
    // clear filled rows
    std::vector<int> cleared_rows;
    
    for (int y = 0; y < GRID_ROWS; y++) {
        
        bool line_filled = true;
        
        for (int x = 0; x < GRID_COLUMNS; x++) {
            
            if (grid[x][y] == none) {
                line_filled = false;
                break;
            }
        }
        
        if (line_filled) {
            ClearRow(y);
            cleared_rows.push_back(y);
        }
    }
    
    // shift grid down
    RecomputeGrid(cleared_rows);
    
    // set score
    score += 10 * (int) cleared_rows.size();
    
    // set level
    if (score > score_milestone) {
        IncreaseLevel();
        score_milestone += 100;
    }
}

int Game::GetScore() {
    
    return score;
}

bool Game::TranslateBlock(TranslateDirection direction) {
    
    int x, y;
    
    if (direction == up) {
        x = 0;
        y = 1;
    }
    else if (direction == down) {
        x = 0;
        y = -1;
        tick_start = Clock::now();
    }
    else if (direction == left) {
        x = -1;
        y = 0;
    }
    else if (direction == right) {
        x = 1;
        y = 0;
    }
    else {
        throw std::runtime_error("error");
    }
    
    Block translated_block = current_block.Translated(x, y);
    
    if (!PlotIsValid(translated_block.plot)) {
        return false;
    }
    
    current_block = translated_block;
    
    return true;
}

void Game::RotateBlock() {
    
    Block rotated_block = current_block.Rotated();
    
    if (!PlotIsValid(rotated_block.plot)) {
        return;
    }
    
    current_block = rotated_block;
}

void Game::Pause() {
    
}

void Game::Resume() {
    
}

Block Game::GetNextBlock() {
    
    return next_block;
}

BlockColor Game::GetColorAt(int x, int y) {
    
    if (GRID_ROWS <= y || GRID_COLUMNS <= x) {
        return none;
    }
    
    for (auto it: current_block.plot) {
        if (it.x == x && it.y == y) {
            return current_block.color;
        }
    }
    
    return grid[x][y];
}

bool Game::IsGameOver() {
    
    return game_over;
}

bool Game::PlotIsValid(Plot plot) {
    
    for (auto& it: plot) {
        
        if (it.x < 0 || it.y < 0 || it.x >= GRID_COLUMNS || it.y >= GRID_ROWS) {
            return false;
        }
        
        if (it.x != floor(it.x) || it.y != floor(it.y)) {
            return false;
        }
        
        if (grid[it.x][it.y] != none) {
            return false;
        }
    }
    
    return true;
}

void Game::PlaceBlock() {
    
    // finalizes the block onto the grid
    for (auto it: current_block.plot) {
        if (it.x < 0 || it.y < 0 || it.x >= GRID_COLUMNS || it.y >= GRID_ROWS) {
            continue;
        }
        if (it.x != floor(it.x) || it.y != floor(it.y)) {
            continue;
        }
        grid[it.x][it.y] = current_block.color;
    }
}

void Game::ClearRow(int y) {
    
    for (int x = 0; x < GRID_COLUMNS; x++) {
        grid[x][y] = none;
    }
}

void Game::RecomputeGrid(std::vector<int> cleared_rows) {
    
    if (cleared_rows.size() == 0) {
        return;
    }
    
    GridType new_grid;
    int y_change = 0;
    
    // copy grid to new_grid, shifting rows after we pass
    // a cleared_row
    for (int y = 0; y < GRID_ROWS; y++) {
        
        if (std::find(cleared_rows.begin(), cleared_rows.end(), y - 1) != cleared_rows.end()) {
            y_change -= 1;
        }
        
        for (int x = 0; x < GRID_COLUMNS; x++) {
            new_grid[x][y+y_change] = grid[x][y];
        }
    }
    
    // finish initializing new_grid
    for (int y = GRID_ROWS + y_change; y < GRID_ROWS; y++) {
        for (int x = 0; x < GRID_COLUMNS; x++) {
            new_grid[x][y] = grid[x][y];
        }
    }
    
    // copy new_grid back to grid
    for (int x = 0; x < GRID_COLUMNS; x++) {
        for (int y = 0; y < GRID_ROWS; y++) {
            grid[x][y] = new_grid[x][y];
        }
    }
}

void Game::IncreaseLevel() {
    
    if (level == easy) {
        level = medium;
    }
    else if (level == medium) {
        level = hard;
    }
    else if (level == hard) {
        level = harder;
    }
}

std::string Game::GetLevelName() {
    
    if (level == easy) {
        return "Easy";
    }
    if (level == medium) {
        return "Medium";
    }
    if (level == hard) {
        return "Hard";
    }
    if (level == harder) {
        return "Harder";
    }
    return "oops.";
}

Level Game::GetLevel()
{
    return level;
}

Clock::duration Game::GetCurrentSpeed() {
    
    if (level == easy) {
        return 1s;
    }
    if (level == medium) {
        return 750ms;
    }
    if (level == hard) {
        return 500ms;
    }
    if (level == harder) {
        return 100ms;
    }
    return 2s;
}
