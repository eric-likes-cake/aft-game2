#include <string>
#include "state/state.h"
#include "state/context.h"
#include "state/state_changer.h"
#include "state/start_screen_state.h"
#include "state/difficulty_screen_state.h"
#include "state/engine_state.h"
#include "state/game_screen_state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_over_screen_state.h"

bool StateChanger::RequestStateChange(std::string id, Context& context)
{
    if (context.state == nullptr) {
        return false;
    }

    State *requested_state;

    if (id == "StartScreen") {
        requested_state = new StartScreenState(context);
    }
    else if (id == "DifficultyScreen") {
        requested_state = new DifficultyScreenState(context);
    }
    else if (id == "GameScreen") {
        requested_state = new GameScreenState(context);
    }
    else if (id == "PauseScreen") {
        requested_state = new PausedGameScreenState(context);
    }
    else if (id == "GameOverScreen") {
        requested_state = new GameOverScreenState(context);
    }
    else if (id == "EngineScreen") {
        requested_state = new EngineState(context);
    }
    else {
        // Requested state isn't defined, return false, do not delete the state object
        return false;
    }

    // memory leak
    //delete context.state;
    context.state = requested_state;
    return true;
}