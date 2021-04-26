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

/*
    Why main must have argc and argv.

    View topic - unresolved external symbol _SDL_main - SDL
    https://forums.libsdl.org/viewtopic.php?p=6757

    On Windows, I have also found that declaring main as
        int main()
    won't do. Your "main" function should be defined as
        int main(int argc, char *argv[])
*/

int main(int argc, char* argv[]) {

    StateChanger::ChangeState("StartScreen");

    while (!State::state->IsQuitted()) {
        State::state->HandleInput();
        State::state->Draw();
        std::this_thread::sleep_for(std::chrono::milliseconds(1000/60));
    }

    return 0;
}
