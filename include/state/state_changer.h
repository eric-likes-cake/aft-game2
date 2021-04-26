#ifndef AFT_GAME2_STATE_CHANGER_INCLUDED
#define AFT_GAME2_STATE_CHANGER_INCLUDED

#include <string>
#include "state/state.h"

class State;

class StateChanger {
public:
    static bool ChangeState(std::string);
};

#endif