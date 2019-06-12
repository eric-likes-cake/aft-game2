#include "state/context.h"
#include "state/state.h"

#include "textentity/canvas.h"

#ifndef ENGINE_STATE_DEFINED
#define ENGINE_STATE_DEFINED

class EngineState : public State {
    Canvas canvas;
public:
    EngineState(Context& context);
    void Draw(Context& context);
    void HandleInput(Context& context);
};

#endif
