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
    
    if (!context.top_scores.size()) {
        return;
    }
    
    AddLabel(1, "Top Scores", context, 300, 200);
    
    int score_place = 1;
    int next_y = 230;
    int widest_w = 0;
    
    std::vector<Record>::iterator it;
    for (it = context.top_scores.begin(); it != context.top_scores.end(); it++) {
        
        std::string label_text = std::to_string(score_place) + ". " + it->GetName();
        Label item = AddLabel(1, label_text, context, 300, next_y);
        score_place += 1;
        next_y += 25;
        widest_w = std::max(widest_w, item.rect.w);
    }
    
    next_y = 230;
    for (it = context.top_scores.begin(); it != context.top_scores.end(); it++) {
        
        std::string label_text = std::to_string(it->GetScore());
        Label item = AddLabel(1, label_text, context, 300 + widest_w + 50, next_y);
        next_y += 25;
    }
}

void StartScreenState::Draw(Context& context) {
    
    State::Draw(context);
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
                        RemoveLabel(1);
                        return;
                    }
                    break;
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
    }
}
