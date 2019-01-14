#include <vector>
#include <string>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "game.h"

#ifndef STATE_H_INCLUDED
#define STATE_H_INCLUDED

// forward declaration for state to use context
class Context;

struct MenuItem {
    
    int id;
    std::string text;
    TTF_Font *font;
    SDL_Color font_color;
    SDL_Surface *surface;
    SDL_Texture *texture;
    SDL_Rect rect;
};

using MenuItems = std::vector<MenuItem>;

class State {
protected:
    MenuItems menu_items;
    MenuItems::iterator selected_menu;
    void MenuUp();
    void MenuDown();
    void AddMenuItem(int id, std::string text, Context& context);
public:
    virtual ~State();
    virtual void Draw(Context& context);
    virtual void HandleInput(Context& context) = 0;
};

#endif
