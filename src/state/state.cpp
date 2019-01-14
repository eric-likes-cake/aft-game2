#include <string>
#include <iostream>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "state/context.h"
#include "state/state.h"

State::~State() {

    for (auto& it: menu_items) {
        free(it.font);
        free(it.surface);
        free(it.texture);
    }
    
    for (auto& it: labels) {
        free(it.font);
        free(it.surface);
        free(it.texture);
    }
}

void State::Draw(Context& context) {
    
    int menu_bottom = 5;
    
    SDL_Rect menu_item_background = {0, 0, 0, 0};
    
    for (auto& it: menu_items) {
        menu_item_background.h = std::max(menu_item_background.h, it.rect.h);
        menu_item_background.w = std::max(menu_item_background.w, it.rect.w);
    }
    
    menu_item_background.w += 10;
    
    for (auto& it: menu_items) {
        
        if (selected_menu->id == it.id) {
            if (SDL_SetRenderDrawColor(context.renderer, 50, 50, 50, SDL_ALPHA_OPAQUE) != 0) {
                std::cerr << "Error setting draw color in State::Draw(Context& context): " << SDL_GetError() << std::endl;
                context.quit = true;
                return;
            }
        }
        else {
            if (SDL_SetRenderDrawColor(context.renderer, 150, 150, 150, SDL_ALPHA_OPAQUE) != 0) {
                std::cerr << "Error setting draw color in State::Draw(Context& context): " << SDL_GetError() << std::endl;
                context.quit = true;
                return;
            }
        }
        
        it.rect.x = 10;
        it.rect.y = menu_bottom;
        menu_item_background.x = 5;
        menu_item_background.y = menu_bottom;
        
        SDL_RenderFillRect(context.renderer, &menu_item_background);
        
        SDL_RenderCopy(context.renderer, it.texture, NULL, &(it.rect));
        menu_bottom += it.rect.h + 5;
    }
    
    for (auto& it: labels) {
        
        SDL_RenderCopy(context.renderer, it.texture, NULL, &(it.rect));
    }
}

void State::MenuUp() {
    
    // if we reach the bottom, wrap to the top
    if (selected_menu == menu_items.begin()) {
        selected_menu = std::prev(menu_items.end());
    }
    
    else {
        selected_menu = std::prev(selected_menu);
    }
}

void State::MenuDown() {
    
    // if we reach the top, wrap to the bottom
    if (selected_menu == std::prev(menu_items.end())) {
        selected_menu = menu_items.begin();
    }
    
    else {
        selected_menu = std::next(selected_menu);
    }
}

void State::AddMenuItem(int id, std::string text, Context& context) {
    
    Label item;
    TTF_Init();
    item.id = id;
    item.font = TTF_OpenFont("NotoSans-Bold.ttf", 24);
    item.font_color = {255, 255, 255, SDL_ALPHA_OPAQUE};
    item.surface = TTF_RenderText_Blended(item.font, text.c_str(), item.font_color);
    item.texture = SDL_CreateTextureFromSurface(context.renderer, item.surface);
    item.rect.x = 0;
    item.rect.y = 0;
    TTF_SizeText(item.font, text.c_str(), &(item.rect.w), &(item.rect.h));
    
    menu_items.push_back(item);
}

Label State::AddLabel(int id, std::string text, Context& context, int x, int y) {
    
    Label item;
    TTF_Init();
    item.id = id;
    item.font = TTF_OpenFont("NotoSans-Bold.ttf", 22);
    item.font_color = {0, 0, 0, SDL_ALPHA_OPAQUE};
    item.surface = TTF_RenderText_Blended(item.font, text.c_str(), item.font_color);
    item.texture = SDL_CreateTextureFromSurface(context.renderer, item.surface);
    item.rect.x = x;
    item.rect.y = y;
    TTF_SizeText(item.font, text.c_str(), &(item.rect.w), &(item.rect.h));
    
    labels.push_back(item);
    
    return item;
}

void State::RemoveLabel(int id) {
    
    std::vector<Label>::iterator it = labels.begin();
    while (it != labels.end()) {
        if (it->id == id) {
            free(it->font);
            free(it->surface);
            free(it->texture);
            labels.erase(it);
        }
        else {
            it++;
        }
    }
}
