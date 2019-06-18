#include "state/context.h"
#include "state/state.h"

#ifndef PAUSED_GAME_SCREEN_STATE_DEFINED
#define PAUSED_GAME_SCREEN_STATE_DEFINED

class PausedGameScreenState : public State {
public:
    PausedGameScreenState(Context& context);
    void Draw(Context& context);
    void HandleInput(Context& context);
private:
    void MenuClick(Label2*, Context& context);
};

#endif
