#include <vector>
#include <string>

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "game.h"

#ifndef STATE_H_INCLUDED
#define STATE_H_INCLUDED

// forward declaration for state to use context
class Context;

struct Label {
    
    int id;
    std::string text;
    TTF_Font *font;
    SDL_Color font_color;
    SDL_Surface *surface;
    SDL_Texture *texture;
    SDL_Rect rect;
};

using Labels = std::vector<Label>;

class State {
protected:
    Labels menu_items;
    Labels::iterator selected_menu;
    Labels labels;
    void MenuUp();
    void MenuDown();
    void AddMenuItem(int id, std::string text, Context& context);
    Label AddLabel(int id, std::string text, Context& context, int x, int y);
    void RemoveLabel(int id);
public:
    virtual ~State();
    virtual void Draw(Context& context);
    virtual void HandleInput(Context& context) = 0;
};

#endif
