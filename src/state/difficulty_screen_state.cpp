#include <curses.h>

#include "state/context.h"
#include "state/state.h"
#include "state/difficulty_screen_state.h"
#include "state/game_screen_state.h"
#include "game.h"

#define EASY_MENU_ITEM      "Easy"
#define MEDIUM_MENU_ITEM    "Medium"
#define HARD_MENU_ITEM      "Hard"

extern GameScreenState game_screen;

DifficultyScreenState::DifficultyScreenState() {
    
    menu_items = {
        EASY_MENU_ITEM,
        MEDIUM_MENU_ITEM,
        HARD_MENU_ITEM
    };
    
    selected_menu = menu_items.begin();
}

void DifficultyScreenState::Draw(Context& context __attribute__((unused))) {
    
    mvprintw(0, 0, "CursesDifficultyScreen");
    
    int row_number = 2;
    
    for (auto it: menu_items) {
        
        if (*selected_menu == it) {
            attron(A_STANDOUT);
        }
        
        mvprintw(row_number++, 1, it.c_str());
        
        attroff(A_STANDOUT);
    }
    
    refresh();
}

void DifficultyScreenState::HandleInput(Context& context) {
    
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
        
        if (*selected_menu == EASY_MENU_ITEM) {
            context.game.level = easy;
        }
        
        else if (*selected_menu == MEDIUM_MENU_ITEM) {
            context.game.level = medium;
        }
        
        else if (*selected_menu == HARD_MENU_ITEM) {
            context.game.level = hard;
        }
        
        context.state = &game_screen;
        clear();
        context.game.StartGame();
    }
}
