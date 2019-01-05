#include <curses.h>

#include "state/context.h"
#include "state/state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_screen_state.h"

extern GameScreenState game_screen;

void PausedGameScreenState::Draw(Context& context __attribute__((unused))) {
    
    mvprintw(0, 0, "PausedGameScreenState");
    
    for (int x = 0; x < GRID_COLUMNS; x++) {
        for (int y = 0; y < GRID_ROWS; y++) {
            
            int curses_row = GRID_ROWS - y;
            
            mvprintw(curses_row, x, " ");
        }
    }
    
    refresh();
}

void PausedGameScreenState::HandleInput(Context& context) {
    
    int ch;
    
    if ((ch = getch()) == ERR) {
        return;
    }
    
    switch (ch) {
        
        case 'p':
        case 'P':
            context.state = &game_screen;
            break;
    }
}
