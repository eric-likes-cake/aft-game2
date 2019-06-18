#include <vector>
#include <string>

#include "state/context.h"
#include "state/state.h"
#include "record.h"
#include "textentity/label.h"

#ifndef START_SCREEN_STATE_DEFINED
#define START_SCREEN_STATE_DEFINED

class StartScreenState : public State {
public:
    StartScreenState(Context& context);
    void Draw(Context& context);
    void HandleInput(Context& context);
private:
    void MenuClick(Label2*, Context& context);
    void InitializeScores();
};

#endif
