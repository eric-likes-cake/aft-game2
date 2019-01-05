#include <curses.h>

#include "block.h"

#include "state/context.h"
#include "state/state.h"
#include "state/game_screen_state.h"
#include "state/paused_game_screen_state.h"
#include "state/game_over_screen_state.h"

extern PausedGameScreenState paused_game_screen;
extern GameOverScreenState game_over_screen;

static const int SCORE_AREA_WIDTH = 20;
static const int BORDER = 1;

static char GetCharColor(BlockColor color) {
    
    switch (color) {
        case white:
            return 'W';
        case green1:
        case green2:
        case green3:
            return 'G';
        case red1:
        case red2:
        case red3:
            return 'R';
        case blue1:
        case blue2:
        case blue3:
            return 'B';
        case none:
            return ' ';
    }
    
    return ' ';
}

void GameScreenState::Draw(Context& context) {
    
    static int area_width = BORDER + GRID_COLUMNS + BORDER + SCORE_AREA_WIDTH + BORDER;
    static int area_height = BORDER + GRID_ROWS + BORDER;
    
    int x, y;
    
    attron(COLOR_PAIR(1));
    
    for (y = 0; y < area_height; y++) {
        mvprintw(y, 0, "%*c", area_width, ' ');
    }
    
    attroff(COLOR_PAIR(1));
    
    context.game.Tick();
    
    for (x = 0; x < GRID_COLUMNS; x++) {
        for (y = 0; y < GRID_ROWS; y++) {
            
            BlockColor color = context.game.GetColorAt(x, y);
            char ch = GetCharColor(color);
            
            int curses_row = GRID_ROWS - y;
            int curses_col = x + 1;
            
            if (color == none)
                mvprintw(curses_row, curses_col, " ");
            else
                mvprintw(curses_row, curses_col, "%c", ch);
        }
    }
    
    int row = 1;
    mvprintw(row, BORDER + GRID_COLUMNS + BORDER, "score: %d", context.game.GetScore());
    
    row += 2;
    mvprintw(row, BORDER + GRID_COLUMNS + BORDER, "level: %s", context.game.GetLevelName().c_str());
    
    if (!context.top_scores.empty()) {
        row += 2;
        mvprintw(row, BORDER + GRID_COLUMNS + BORDER, "top score: %d", context.top_scores[0].GetScore());
    }
    
    row += 2;
    mvprintw(row, BORDER + GRID_COLUMNS + BORDER, "next block:");
    
    row += 2;
    Block next_block = context.game.GetNextBlock();
    
    for (auto it: next_block.plot) {
        
        int curses_row = GRID_ROWS - it.y - BORDER + row;
        int curses_col = it.x + 1 - next_block.center.x + BORDER + GRID_COLUMNS + BORDER + 1;
        char ch = GetCharColor(next_block.color);
        
        mvprintw(curses_row, curses_col, "%c", ch);
    }
    
    refresh();
    
    if (context.game.IsGameOver()) {
        context.state = &game_over_screen;
    }
}

void GameScreenState::HandleInput(Context& context) {
    
    int ch, arrow = 0;
    
    if ((ch = getch()) == ERR) {
        return;
    }
    
    if (ch == '\033') {
        ch = getch();
        arrow = getch();
    }
    
    switch (arrow) {
        
        case 'A':
            context.game.RotateBlock();
            break;
        case 'B':
            context.game.TranslateBlock(down);
            break;
        case 'C':
            context.game.TranslateBlock(right);
            break;
        case 'D':
            context.game.TranslateBlock(left);
            break;
    }
    
    if (arrow != 0) {
        return;
    }
    
    switch (ch) {
        
        case 'q':
        case 'Q':
            context.quit = true;
            endwin();
            break;
        case 'p':
        case 'P':
            context.state = &paused_game_screen;
            break;
        case '*':
            context.game.TranslateBlock(up);
            break;
    }
}
