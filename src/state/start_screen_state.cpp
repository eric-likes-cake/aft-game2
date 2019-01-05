#include <curses.h>
#include <vector>
#include <string>

#include "state/context.h"
#include "state/state.h"
#include "state/start_screen_state.h"
#include "state/difficulty_screen_state.h"
#include "record.h"

#define START_MENU  "Start a game"
#define QUIT_MENU   "Quit"
#define CLEAR_MENU  "Clear top scores"

extern DifficultyScreenState difficulty_screen;

StartScreenState::StartScreenState() {
    
    menu_items = {
        START_MENU,
        QUIT_MENU,
        CLEAR_MENU
    };
    
    selected_menu = menu_items.begin();
}

void StartScreenState::Draw(Context& context __attribute__((unused))) {
    
    mvprintw(0, 0, "Amazing Falling Tetromino Game");
    
    int row_number = 2;
    
    for (auto it: menu_items) {
        
        if (*selected_menu == it) {
            attron(A_STANDOUT);
        }
        
        mvprintw(row_number++, 1, it.c_str());
        
        attroff(A_STANDOUT);
    }
    
    if (context.top_scores.empty()) {
        return;
    }
    
    std::vector<Record>::iterator it;
    int i = 1;
    
    mvprintw(2, 20, "Top scores:");
    mvprintw(3, 20, "   %*s Score", -context.score_name_width, "Name");
    
    row_number = 4;
    
    for (it = context.top_scores.begin(); it != context.top_scores.end(); it++, i++, row_number++) {
        mvprintw(row_number, 20, "%d. %*s %5d\n", i, -context.score_name_width, it->GetName().c_str(), it->GetScore());
    }
}

void StartScreenState::HandleInput(Context& context) {
    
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
            MenuUp();
            break;
        case 'B':
            MenuDown();
            break;
        case 'C':
            break;
        case 'D':
            break;
    }
    
    if (ch == 10) {
        if (*selected_menu == START_MENU) {
            context.state = &difficulty_screen;
            clear();
            return;
        }
        
        if (*selected_menu == QUIT_MENU) {
            context.quit = true;
            endwin();
            return;
        }
        
        if (*selected_menu == CLEAR_MENU) {
            Record::DeleteScoresFile();
            context.top_scores.clear();
            clear();
            return;
        }
    }
}
