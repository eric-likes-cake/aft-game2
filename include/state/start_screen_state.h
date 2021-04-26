#include <vector>
#include <string>

#include "state/state.h"
#include "record.h"
#include "textentity/label.h"

#ifndef START_SCREEN_STATE_DEFINED
#define START_SCREEN_STATE_DEFINED

class StartScreenState final : public State {
public:
    StartScreenState();
    void Draw();
    void HandleInput();
    void DeleteThis();
private:
    void MenuClick(Label2*);
    void InitializeScores();
};

#endif
