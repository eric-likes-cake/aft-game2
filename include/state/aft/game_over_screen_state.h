#include "state/state.h"

#ifndef GAME_OVER_SCREEN_STATE_DEFINED
#define GAME_OVER_SCREEN_STATE_DEFINED

using namespace EGC2;

namespace EGC2::Aft {
    class GameOverScreenState final : public State {
    public:
        GameOverScreenState();
        void Draw();
        void HandleInput();
        void DeleteThis();
    };
}

#endif
