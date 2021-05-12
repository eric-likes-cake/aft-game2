#include "state/state.h"

#ifndef PAUSED_GAME_SCREEN_STATE_DEFINED
#define PAUSED_GAME_SCREEN_STATE_DEFINED

using namespace EGC2;

namespace EGC2::Aft {
    class PausedGameScreenState final : public State {
    public:
        PausedGameScreenState();
        void Draw();
        void HandleInput();
        void DeleteThis();
    private:
        void MenuClick();
    };
}

#endif
