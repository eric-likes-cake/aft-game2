#include <vector>
#include <iostream>
#include <algorithm>

#include "SDL.h"

#include "state/context.h"
#include "state/state.h"
#include "state/difficulty_screen_state.h"
#include "state/start_screen_state.h"
#include "state/game_screen_state.h"
#include "game.h"

static const int kMenuItemVerticalSpace = 5;

DifficultyScreenState::DifficultyScreenState(Context& context) {
    
    SDL_Color white = {255, 255, 255, SDL_ALPHA_OPAQUE};
    
    SDL_Rect menu_item_rect = {10, kMenuItemVerticalSpace, 0, 0};
    Label easy_label(1, "Easy", white, menu_item_rect, context.renderer);
    
    menu_item_rect.y += easy_label.rect.h + kMenuItemVerticalSpace;
    Label medium_label(2, "Medium", white, menu_item_rect, context.renderer);
    
    menu_item_rect.y += medium_label.rect.h + kMenuItemVerticalSpace;
    Label hard_label(3, "Hard", white, menu_item_rect, context.renderer);
    
    menu_item_rect.y += hard_label.rect.h + kMenuItemVerticalSpace;
    Label go_back_label(4, "Go back", white, menu_item_rect, context.renderer);
    
    menu_items.push_back(easy_label);
    menu_items.push_back(medium_label);
    menu_items.push_back(hard_label);
    menu_items.push_back(go_back_label);
    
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
                    if (selected_menu->id == 4) {
                        delete this;
                        context.state = new StartScreenState(context);
                    }
                    else {
                        delete this;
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
