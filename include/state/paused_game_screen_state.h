#include "state/context.h"
#include "state/state.h"

#ifndef PAUSED_GAME_SCREEN_STATE_DEFINED
#define PAUSED_GAME_SCREEN_STATE_DEFINED

class PausedGameScreenState final : public State {
public:
    PausedGameScreenState(Context& context);
    void Draw();
    void HandleInput();
private:
    void MenuClick(Label2*);
};

#endif
