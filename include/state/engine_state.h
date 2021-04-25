#include <string>
#include "state/context.h"
#include "state/state.h"
#include "textentity/label.h"

#ifndef ENGINE_STATE_DEFINED
#define ENGINE_STATE_DEFINED

class EngineState final : public State {
    bool engine_buttons_visible;
    // this canvas is where the tool will place new labels and generate json from
    Canvas workspace;
    // this canvas is used to edit details for a new label
    Canvas label_form;
    // state
    bool is_edit_label_mode = false;
    std::string edit_label_form_key;
    std::string edit_label_key;
    Label2 *dragged_label;
    bool is_edit_menu_mode = false;
    std::string edit_menu_key;

public:
    EngineState(Context& context);
    void Draw();
    void HandleInput();

private:
    void NewLabel();
    void EditLabel(std::string label_key);
    void ApplyLabelChange(SDL_Event event);
    void NewMenuItem();
    void EditMenuItem(std::string label_key);
};

#endif
