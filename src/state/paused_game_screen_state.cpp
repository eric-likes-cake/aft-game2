#include <iostream>
#include <SDL2/SDL.h>

#include "state/context.h"
#include "state/state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_screen_state.h"

static const int kMenuItemVerticalSpace = 5;

PausedGameScreenState::PausedGameScreenState(Context& context) {
    
    SDL_Color white = {255, 255, 255, SDL_ALPHA_OPAQUE};
    
    SDL_Rect menu_item_rect = {10, kMenuItemVerticalSpace, 0, 0};
    Label continue_label(1, "Continue", white, menu_item_rect, context.renderer);
    
    menu_item_rect.y += continue_label.rect.h + kMenuItemVerticalSpace;
    Label exit_label(2, "Exit", white, menu_item_rect, context.renderer);
    
    menu_items.push_back(continue_label);
    menu_items.push_back(exit_label);
    
    selected_menu = menu_items.begin();
}

void PausedGameScreenState::Draw(Context& context) {
    
    State::Draw(context);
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
