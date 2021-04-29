#include <string>
#include "state/state.h"
#include "textentity/label.h"

#ifndef ENGINE_STATE_DEFINED
#define ENGINE_STATE_DEFINED

// this state has been completely nerfed for now.
// i need to start fresh, though it's a bit moot at this point.
class EngineState final : public State {
    // this canvas is where the tool will place new labels and generate json from
    Canvas workspace;
    int next_label_id;
public:
    EngineState();
    void Draw();
    void HandleInput();
    void DeleteThis();
    void MenuClick();
    void CreateLabel();
    void CreateMenuItem();
};

#endif
