#include <vector>
#include <string>
#include <memory>

#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/canvas.h"
#include "game.h"

#ifndef STATE_H_INCLUDED
#define STATE_H_INCLUDED

class State {
public:
    static const int kScreenWidth;
    static const int kScreenHeight;
    static Game game;
    static State *state;
    static bool quit;
    static SDL_Window *window;
    static SDL_Renderer *renderer;
    int mouse_x;
    int mouse_y;
protected:
    Canvas canvas;
public:
    State();
    virtual void Draw() = 0;
    virtual void HandleInput() = 0;
    virtual void DeleteThis() = 0;
    void Clear();
    bool IsQuitted();
private:
    void InitStatic();
};

#endif
