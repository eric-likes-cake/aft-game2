#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <algorithm>

#include "SDL.h"
#include "game.h"
#include "record.h"
#include "state/context.h"

int main(int argc, char *argv[]) {

    std::vector<Record> top_scores = Record::GetTopScores();

    Game game;
    Context context(game, false, top_scores);

    while (!context.IsQuitted()) {
        context.Action();
        std::this_thread::sleep_for(std::chrono::milliseconds(1000/60));
    }

    return 0;
}
