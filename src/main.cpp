#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <algorithm>

#include "game.h"
#include "state/context.h"
#include "state/state.h"
#include "state/start_screen_state.h"

extern StartScreenState start_screen;

int main() {
    
    std::vector<Record> top_scores = Record::GetTopScores();
    std::string longest_name = std::max_element(top_scores.begin(), top_scores.end(), RecordNameCompare)->GetName();
    
    Game game;
    Context context(game, &start_screen, false, top_scores, longest_name.length());
    
    while (!context.IsQuitted()) {
        context.Draw();
        context.HandleInput();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    
    return 0;
}
