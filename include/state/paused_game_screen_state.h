#include "state/state.h"

#ifndef PAUSED_GAME_SCREEN_STATE_DEFINED
#define PAUSED_GAME_SCREEN_STATE_DEFINED

class PausedGameScreenState final : public State {
public:
    PausedGameScreenState();
    void Draw();
    void HandleInput();
    void DeleteThis();
private:
    void MenuClick(Label2*);
};

#endif
