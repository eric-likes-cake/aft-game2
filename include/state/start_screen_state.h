#include "state/state.h"

#ifndef START_SCREEN_STATE_DEFINED
#define START_SCREEN_STATE_DEFINED

class StartScreenState final : public State {
public:
    StartScreenState();
    void Draw();
    void HandleInput();
    void DeleteThis();
private:
    void MenuClick();
    void InitializeScores();
};

#endif
