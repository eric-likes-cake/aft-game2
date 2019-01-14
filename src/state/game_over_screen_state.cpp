#include <iostream>

#include <SDL2/SDL.h>

#include "state/context.h"
#include "state/state.h"
#include "state/game_over_screen_state.h"

GameOverScreenState::GameOverScreenState(Context& context __attribute__((unused))) {
    
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    
    Label game_over_label(1, "Game Over", black, {250, 200, 0, 0}, context.renderer);
    labels.push_back(game_over_label);
    
    selected_menu = menu_items.begin();
}

void GameOverScreenState::Draw(Context& context __attribute__((unused))) {
    
    State::Draw(context);
}

void GameOverScreenState::HandleInput(Context& context) {
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        
        if (event.type == SDL_QUIT) {
            context.quit = true;
        }
        
        if (event.type == SDL_KEYDOWN) {
            switch (event.key.keysym.sym) {
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
    }
}
