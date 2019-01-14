#include <SDL2/SDL.h>
#include <iostream>

#include "block.h"

#include "state/context.h"
#include "state/state.h"
#include "state/game_screen_state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_over_screen_state.h"

static const int SCORE_AREA_WIDTH = 20;
static const int BORDER = 1;

GameScreenState::GameScreenState(Context& context __attribute__((unused))) {
    
}

void GameScreenState::Draw(Context& context) {
    
//     static int area_width = BORDER + GRID_COLUMNS + BORDER + SCORE_AREA_WIDTH + BORDER;
//     static int area_height = BORDER + GRID_ROWS + BORDER;
//     
//     int x, y;
//     
//     attron(COLOR_PAIR(1));
//     
//     for (y = 0; y < area_height; y++) {
//         mvprintw(y, 0, "%*c", area_width, ' ');
//     }
//     
//     attroff(COLOR_PAIR(1));
//     
//     context.game.Tick();
//     
//     for (x = 0; x < GRID_COLUMNS; x++) {
//         for (y = 0; y < GRID_ROWS; y++) {
//             
//             BlockColor color = context.game.GetColorAt(x, y);
//             char ch = GetCharColor(color);
//             
//             int curses_row = GRID_ROWS - y;
//             int curses_col = x + 1;
//             
//             if (color == none)
//                 mvprintw(curses_row, curses_col, " ");
//             else
//                 mvprintw(curses_row, curses_col, "%c", ch);
//         }
//     }
//     
//     int row = 1;
//     mvprintw(row, BORDER + GRID_COLUMNS + BORDER, "score: %d", context.game.GetScore());
//     
//     row += 2;
//     mvprintw(row, BORDER + GRID_COLUMNS + BORDER, "level: %s", context.game.GetLevelName().c_str());
//     
//     if (!context.top_scores.empty()) {
//         row += 2;
//         mvprintw(row, BORDER + GRID_COLUMNS + BORDER, "top score: %d", context.top_scores[0].GetScore());
//     }
//     
//     row += 2;
//     mvprintw(row, BORDER + GRID_COLUMNS + BORDER, "next block:");
//     
//     row += 2;
//     Block next_block = context.game.GetNextBlock();
//     
//     for (auto it: next_block.plot) {
//         
//         int curses_row = GRID_ROWS - it.y - BORDER + row;
//         int curses_col = it.x + 1 - next_block.center.x + BORDER + GRID_COLUMNS + BORDER + 1;
//         char ch = GetCharColor(next_block.color);
//         
//         mvprintw(curses_row, curses_col, "%c", ch);
//     }
//     
//     refresh();
//     
    if (context.game.IsGameOver()) {
        delete this;
        context.state = new GameOverScreenState(context);
    }
}

void GameScreenState::HandleInput(Context& context) {
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_UP:
                    context.game.RotateBlock();
                    break;
                case SDLK_DOWN:
                    context.game.TranslateBlock(down);
                    break;
                case SDLK_LEFT:
                    context.game.TranslateBlock(left);
                    break;
                case SDLK_RIGHT:
                    context.game.TranslateBlock(right);
                    break;
                case SDLK_p:
                    delete this;
                    context.state = new PausedGameScreenState(context);
                    break;
                case SDLK_0:
                    delete this;
                    context.state = new GameOverScreenState(context);
                    break;
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
    }
}
