#include "state/state.h"

#ifndef START_SCREEN_STATE_DEFINED
#define START_SCREEN_STATE_DEFINED

namespace EGC2 {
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
}

#endif
