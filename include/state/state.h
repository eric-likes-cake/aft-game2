#include <vector>
#include <string>
#include <memory>

#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/canvas.h"
#include "game.h"
#include "state/context.h"

#ifndef STATE_H_INCLUDED
#define STATE_H_INCLUDED

class State {
protected:
    Context& context;
    Canvas canvas;
public:
    State(Context& context);
    virtual void Draw() = 0;
    virtual void HandleInput() = 0;
};

#endif
