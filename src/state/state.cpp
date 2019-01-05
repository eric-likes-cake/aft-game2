#include <string>
#include <curses.h>

#include "state/context.h"
#include "state/state.h"
#include "state/start_screen_state.h"
#include "state/difficulty_screen_state.h"
#include "state/game_screen_state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_over_screen_state.h"

StartScreenState        start_screen;
DifficultyScreenState   difficulty_screen;
GameScreenState         game_screen;
PausedGameScreenState   paused_game_screen;
GameOverScreenState     game_over_screen;

void State::MenuUp() {
    
    // if we reach the bottom, wrap to the top
    if (selected_menu == menu_items.begin()) {
        selected_menu = std::prev(menu_items.end());
    }
    
    else {
        selected_menu = std::prev(selected_menu);
    }
}

void State::MenuDown() {
    
    // if we reach the top, wrap to the bottom
    if (selected_menu == std::prev(menu_items.end())) {
        selected_menu = menu_items.begin();
    }
    
    else {
        selected_menu = std::next(selected_menu);
    }
}
