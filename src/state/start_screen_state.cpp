#include <vector>
#include <iostream>
#include <algorithm>
#include <stdio.h>
#include <sstream>

#include "SDL.h"

#include "state/context.h"
#include "state/state.h"
#include "state/start_screen_state.h"
#include "state/difficulty_screen_state.h"
#include "state/engine_state.h"
#include "record.h"

#include "textentity/canvas.h"
#include "textentity/label.h"

static const int kMenuItemVerticalSpace = 5;
static const int kTopScoresMenuGroupID = 4;

StartScreenState::StartScreenState(Context& context) {
    
    SDL_Color white = {255, 255, 255, SDL_ALPHA_OPAQUE};
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    
    SDL_Rect menu_item_rect = {10, kMenuItemVerticalSpace, 0, 0};
    Label start_label(1, "Start a game", white, menu_item_rect, context.renderer);
    
    menu_item_rect.y += start_label.rect.h + kMenuItemVerticalSpace;
    Label quit_label(2, "Quit", white, menu_item_rect, context.renderer);
    
    menu_item_rect.y += quit_label.rect.h + kMenuItemVerticalSpace;
    Label clear_label(3, "Clear top scores", white, menu_item_rect, context.renderer);
    
    menu_item_rect.y += clear_label.rect.h + kMenuItemVerticalSpace;
    Label engine_label(4, "Go to Engine", white, menu_item_rect, context.renderer);
    
    menu_items.push_back(start_label);
    menu_items.push_back(quit_label);
    menu_items.push_back(clear_label);
    menu_items.push_back(engine_label);
    
    selected_menu = menu_items.begin();
    
    if (!context.top_scores.size()) {
        return;
    }
    
    Label top_scores_label(kTopScoresMenuGroupID, "Top Scores", black, {300, 200, 0, 0}, context.renderer);
    labels.push_back(top_scores_label);
    
    int score_place = 1;
    int next_y = top_scores_label.rect.y + top_scores_label.rect.h;
    int widest_w = 0;
    
    std::vector<Record>::iterator it;
    for (it = context.top_scores.begin(); it != context.top_scores.end(); it++) {
        
        std::string label_text = std::to_string(score_place) + ". " + it->GetName();
        Label item(kTopScoresMenuGroupID, label_text, black, {top_scores_label.rect.x, next_y, 0, 0}, context.renderer);
        labels.push_back(item);
        score_place += 1;
        next_y += 25;
        widest_w = std::max(widest_w, item.rect.w);
    }
    
    next_y = top_scores_label.rect.y + top_scores_label.rect.h;
    for (it = context.top_scores.begin(); it != context.top_scores.end(); it++) {
        std::string label_text = std::to_string(it->GetScore());
        Label item(kTopScoresMenuGroupID, label_text, black, {top_scores_label.rect.x + widest_w + 50, next_y, 0, 0}, context.renderer);
        labels.push_back(item);
        next_y += 25;
    }
    
    canvas.AddLabel("test-label", Label2(
        canvas.GetManagedFont("NotoSans-Bold.ttf", 24), context.renderer, black, {275, 175, 0, 0}, "Test Label2"
    ));
}
void StartScreenState::Draw(Context& context) {
    
    State::Draw(context);
    canvas.DrawLabels();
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
                        auto it = labels.begin();
                        while (it != labels.end()) {
                            if (it->id == kTopScoresMenuGroupID) {
                                it->Free();
                                it = labels.erase(it);
                            }
                            else {
                                it++;
                            }
                        }
                        return;
                    }
                    if (selected_menu->id == 4) {
                        delete this;
                        context.state = new EngineState(context);
                        return;
                    }
                    break;
                default:
                    std::cout << "unhandled key: " << SDL_GetKeyName(event.key.keysym.sym) << std::endl;
            }
        }
        
        if (event.type == SDL_MOUSEMOTION) {
            // printf("\rMouse Motion - x: %d, y: %d", event.motion.x, event.motion.y);
            
            Label2 *label = canvas.GetLabel("test-label");
            if (label != nullptr) {
                label->SetRect({event.motion.x, event.motion.y, 0 ,0});
                std::ostringstream newtext;
                newtext << "(" << event.motion.x << ", " << event.motion.y << ")";
                label->SetText(newtext.str());
            }
        }
    }
}
