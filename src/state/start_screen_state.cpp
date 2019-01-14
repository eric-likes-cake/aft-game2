#include <vector>
#include <iostream>
#include <algorithm>
#include <stdio.h>

#include <SDL2/SDL.h>

#include "state/context.h"
#include "state/state.h"
#include "state/start_screen_state.h"
#include "state/difficulty_screen_state.h"
#include "record.h"

StartScreenState::StartScreenState(Context& context) {
    
    AddMenuItem(1, "Start a game", context);
    AddMenuItem(2, "Quit", context);
    AddMenuItem(3, "Clear top scores", context);
    
    selected_menu = menu_items.begin();
}

void StartScreenState::Draw(Context& context) {
    
    State::Draw(context);
    //     std::vector<Record>::iterator it;
    //     
    //     for (it = context.top_scores.begin(); it != context.top_scores.end(); it++) {
    //     }
}

void StartScreenState::HandleInput(Context& context) {
    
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
                        delete this;
                        context.state = new DifficultyScreenState(context);
                        return;
                    }
                    if (selected_menu->id == 2) {
                        context.quit = true;
                        return;
                    }
                    if (selected_menu->id == 3) {
                        Record::DeleteScoresFile();
                        context.top_scores.clear();
                        return;
                    }
                    break;
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
    }
}
