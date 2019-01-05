#include <curses.h>

#include "state/context.h"
#include "state/state.h"
#include "state/game_over_screen_state.h"

void GameOverScreenState::Draw(Context& context __attribute__((unused))) {
    
    mvprintw(0, 0, "CursesScoreEntryScreen");
    refresh();
}

void GameOverScreenState::HandleInput(Context& context __attribute__((unused))) {
    
}
