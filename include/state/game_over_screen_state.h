#include <string>
#include "state/state.h"
#include "record.h"

#ifndef GAME_OVER_SCREEN_STATE_DEFINED
#define GAME_OVER_SCREEN_STATE_DEFINED

class GameOverScreenState final : public State {
public:
    GameOverScreenState();
    void Draw();
    void HandleInput();
    void DeleteThis();
};

#endif
