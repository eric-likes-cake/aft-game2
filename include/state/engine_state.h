#include "state/context.h"
#include "state/state.h"

#ifndef ENGINE_STATE_DEFINED
#define ENGINE_STATE_DEFINED

class EngineState : public State {
    bool engine_buttons_visible;
    // this canvas is where the tool will place new labels and generate json from
    Canvas workspace;
    // this canvas is used to edit details for a new label
    Canvas editlabel;
public:
    EngineState(Context& context);
    void Draw(Context& context);
    void HandleInput(Context& context);
    void NewLabel(Context& context);
    void ApplyLabelChange(SDL_Event event, Context& context);
};

#endif
