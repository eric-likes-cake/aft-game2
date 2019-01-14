#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <algorithm>

#include "game.h"
#include "record.h"
#include "state/context.h"

int main() {
    
    std::vector<Record> top_scores = Record::GetTopScores();
    std::string longest_name = std::max_element(top_scores.begin(), top_scores.end(), RecordNameCompare)->GetName();
    
    Game game;
    Context context(game, false, top_scores, longest_name.length());
    
    while (!context.IsQuitted()) {
        context.Action();
        std::this_thread::sleep_for(std::chrono::milliseconds(1000/60));
    }
    
    return 0;
}
