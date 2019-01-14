#include <iostream>
#include <SDL2/SDL.h>

#include "state/context.h"
#include "state/state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_screen_state.h"

PausedGameScreenState::PausedGameScreenState(Context& context) {
    
    AddMenuItem(1, "Continue", context); 
    AddMenuItem(2, "Exit", context);
    
    selected_menu = menu_items.begin();
}

void PausedGameScreenState::Draw(Context& context) {
    
    State::Draw(context);
    
//     mvprintw(0, 0, "PausedGameScreenState");
//     
//     for (int x = 0; x < GRID_COLUMNS; x++) {
//         for (int y = 0; y < GRID_ROWS; y++) {
//             
//             int curses_row = GRID_ROWS - y;
//             
//             mvprintw(curses_row, x, " ");
//         }
//     }
//     
//     refresh();
}

void PausedGameScreenState::HandleInput(Context& context) {
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_UP:
                    MenuDown();
                    break;
                case SDLK_DOWN:
                    MenuUp();
                    break;
                case SDLK_RETURN:
                case SDLK_RETURN2:
                case SDLK_KP_ENTER:
                    if (selected_menu->id == 2) {
                        context.quit = true;
                        return;
                    }
                    delete this;
                    context.state = new GameScreenState(context);
                    break;
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
    }
}
