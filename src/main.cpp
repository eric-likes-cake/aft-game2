#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <algorithm>

#include "SDL.h"
#include "game.h"
#include "state/context.h"

int main() {

    Game game;
    Context context(game, false);

    while (!context.IsQuitted()) {
        context.Action();
        std::this_thread::sleep_for(std::chrono::milliseconds(1000/60));
    }

    return 0;
}
