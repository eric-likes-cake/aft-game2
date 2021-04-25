#include "state/context.h"
#include "state/state.h"

#ifndef GAME_OVER_SCREEN_STATE_DEFINED
#define GAME_OVER_SCREEN_STATE_DEFINED

class GameOverScreenState final : public State {
public:
    GameOverScreenState(Context& context);
    void Draw();
    void HandleInput();
};

#endif
