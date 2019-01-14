#include <string>
#include <iostream>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "state/context.h"
#include "state/state.h"

Label::Label(int _id, std::string _text, SDL_Color _font_color, SDL_Rect _rect, SDL_Renderer *_renderer) :
    id(_id),
    text(_text),
    font_color(_font_color),
    rect(_rect),
    renderer(_renderer)
{
    TTF_Init();
    font = TTF_OpenFont("NotoSans-Bold.ttf", 24);
    surface = TTF_RenderText_Blended(font, text.c_str(), font_color);
    texture = SDL_CreateTextureFromSurface(renderer, surface);
    rect = rect;
    TTF_SizeText(font, text.c_str(), &(rect.w), &(rect.h));
}

void Label::Free() {
    TTF_CloseFont(font);
    font = 0;
    SDL_FreeSurface(surface);
    surface = 0;
    SDL_DestroyTexture(texture);
    texture = 0;
}

State::~State() {
    
    for (auto& it: menu_items) {
        it.Free();
    }
    
    for (auto& it: labels) {
        it.Free();
    }
}

static const int kMenuItemBackgroundBorder = 5;

void State::Draw(Context& context) {
    
    SDL_Rect menu_item_background = {0, 0, 0, 0};
    
    for (auto& it: menu_items) {
        menu_item_background.h = std::max(menu_item_background.h, it.rect.h);
        menu_item_background.w = std::max(menu_item_background.w, it.rect.w);
    }
    
    menu_item_background.w += kMenuItemBackgroundBorder * 2;
    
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
        
        menu_item_background.x = it.rect.x - kMenuItemBackgroundBorder;
        menu_item_background.y = it.rect.y;
        
        SDL_RenderFillRect(context.renderer, &menu_item_background);
        
        SDL_RenderCopy(context.renderer, it.texture, NULL, &(it.rect));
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
