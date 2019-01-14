#include <vector>
#include <iostream>
#include <algorithm>

#include <SDL2/SDL.h>

#include "state/context.h"
#include "state/state.h"
#include "state/difficulty_screen_state.h"
#include "state/start_screen_state.h"
#include "state/game_screen_state.h"
#include "game.h"

#define EASY_MENU_ITEM      "Easy"
#define MEDIUM_MENU_ITEM    "Medium"
#define HARD_MENU_ITEM      "Hard"

DifficultyScreenState::DifficultyScreenState(Context& context) {
    
    AddMenuItem(1, "Easy", context);
    AddMenuItem(2, "Medium", context);
    AddMenuItem(3, "Hard", context);
    AddMenuItem(4, "Go back", context);
    
    selected_menu = menu_items.begin();
}

void DifficultyScreenState::Draw(Context& context) {
    
    State::Draw(context);
}

void DifficultyScreenState::HandleInput(Context& context) {
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                case SDLK_UP:
                    MenuUp();
                    break;
                case SDLK_DOWN:
                    MenuDown();
                    break;
                case SDLK_RETURN:
                case SDLK_RETURN2:
                case SDLK_KP_ENTER:
                    if (selected_menu->id == 1) {
                        context.game.level = easy;
                    }
                    if (selected_menu->id == 2) {
                        context.game.level = medium;
                    }
                    if (selected_menu->id == 3) {
                        context.game.level = hard;
                    }
                    delete this;
                    if (selected_menu->id == 4) {
                        context.state = new StartScreenState(context);
                    }
                    else {
                        context.state = new GameScreenState(context);
                        context.game.StartGame();
                    }
                    return;
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
    }
}
