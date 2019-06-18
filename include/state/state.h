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

class State {
protected:
    Canvas canvas;
public:
    virtual void Draw(Context& context) = 0;
    virtual void HandleInput(Context& context) = 0;
};

#endif
