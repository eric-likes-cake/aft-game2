#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <algorithm>

#include "SDL.h"
#include "game.h"
#include "state/state.h"
#include "state/state_changer.h"

// need to include args for windows build with sdl2
int main(int argc, char *argv[]) {

    StateChanger::ChangeState("StartScreen");

    while (!State::state->IsQuitted()) {
        State::state->HandleInput();
        State::state->Draw();
        std::this_thread::sleep_for(std::chrono::milliseconds(1000/60));
    }

    return 0;
}
