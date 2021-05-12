#ifndef AFT_GAME2_STATE_CHANGER_INCLUDED
#define AFT_GAME2_STATE_CHANGER_INCLUDED

#include <string>

namespace EGC2 {
    class StateChanger {
    public:
        static bool ChangeState(std::string);
    };
}

#endif