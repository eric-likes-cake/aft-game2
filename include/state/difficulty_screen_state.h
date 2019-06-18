#include "state/context.h"
#include "state/state.h"

#ifndef DIFFICULTY_SCREEN_STATE_DEFINED
#define DIFFICULTY_SCREEN_STATE_DEFINED

class DifficultyScreenState : public State {
public:
    DifficultyScreenState(Context& context);
    void Draw(Context& context);
    void HandleInput(Context& context);
private:
    void MenuClick(Label2*, Context& context);
};

#endif
