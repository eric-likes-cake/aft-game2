#ifndef AFT_GAME2_STATE_CHANGER_INCLUDED
#define AFT_GAME2_STATE_CHANGER_INCLUDED

#include <string>
#include "state/state.h"
#include "state/context.h"

class State;

class StateChanger {
public:
    static bool RequestStateChange(std::string, Context&);
};

#endif