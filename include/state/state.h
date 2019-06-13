#include <vector>
#include <string>
#include <memory>

#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/canvas.h"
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
    SDL_Renderer *renderer;
    Label(int _id, std::string _text, SDL_Color _font_color, SDL_Rect _rect, SDL_Renderer *_renderer);
    void Free();
};

using Labels = std::vector<Label>;

class State {
protected:
    Labels menu_items;
    Labels::iterator selected_menu;
    Labels labels;
    Canvas canvas;
    void MenuUp();
    void MenuDown();
public:
    virtual ~State();
    virtual void Draw(Context& context);
    virtual void HandleInput(Context& context) = 0;
};

#endif
