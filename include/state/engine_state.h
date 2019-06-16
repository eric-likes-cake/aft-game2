#include "state/context.h"
#include "state/state.h"

#ifndef ENGINE_STATE_DEFINED
#define ENGINE_STATE_DEFINED

class EngineState : public State {
    bool engine_buttons_visible;
    // this canvas is where the tool will place new labels and generate json from
    Canvas workspace;
    // this canvas is used to edit details for a new label
    Canvas label_form;
    // state
    bool drag = false;
    bool edit_label = false;
    std::string edit_form_key;
    std::string edit_label_key;
    bool trash_hover = false;
public:
    EngineState(Context& context);
    void Draw(Context& context);
    void HandleInput(Context& context);
    void NewLabel(Context& context);
    void EditLabel(Context& context, std::string label_key);
    void ApplyLabelChange(SDL_Event event, Context& context);
};

#endif
