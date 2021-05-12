#include <string>
#include "state/state.h"
#include "state/state_changer.h"
#include "state/start_screen_state.h"
#include "state/aft/difficulty_screen_state.h"
#include "state/aft/game_screen_state.h"
#include "state/aft/paused_game_screen_state.h"
#include "state/aft/game_over_screen_state.h"
#include "state/engine_state.h"

using namespace EGC2;

bool StateChanger::ChangeState(std::string id)
{
    State *next_state = nullptr;

    if (id == "StartScreen") {
        next_state = new StartScreenState();
    }
    else if (id == "AftDifficultyScreen") {
        next_state = new DifficultyScreenState();
    }
    else if (id == "AftGameScreen") {
        next_state = new GameScreenState();
    }
    else if (id == "AftPauseScreen") {
        next_state = new PausedGameScreenState();
    }
    else if (id == "AftGameOverScreen") {
        next_state = new GameOverScreenState();
    }
    else if (id == "EngineScreen") {
        next_state = new EngineState();
    }
    else {
        return false;
    }

    if (State::state != nullptr) {
        State::state->DeleteThis();
    }
    
    State::state = next_state;
    
    return true;
}