#include "state/state.h"

#ifndef DIFFICULTY_SCREEN_STATE_DEFINED
#define DIFFICULTY_SCREEN_STATE_DEFINED

using namespace EGC2;

namespace EGC2::Aft {
    class DifficultyScreenState final : public State {
    public:
        DifficultyScreenState();
        void Draw();
        void HandleInput();
        void DeleteThis();
    private:
        void MenuClick();
    };
}

#endif
