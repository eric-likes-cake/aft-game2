#include "state/context.h"
#include "state/state.h"

#ifndef DIFFICULTY_SCREEN_STATE_DEFINED
#define DIFFICULTY_SCREEN_STATE_DEFINED

class DifficultyScreenState final : public State {
public:
    DifficultyScreenState(Context& context);
    void Draw();
    void HandleInput();
private:
    void MenuClick(Label2*);
};

#endif
