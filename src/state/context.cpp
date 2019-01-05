#include <curses.h>
#include <locale.h>

#include "state/context.h"
#include "state/state.h"
#include "game.h"
#include "record.h"

Context::Context(Game& _game, State *_state, bool _quit, std::vector<Record> _top_scores, int _score_name_width) :
    game(_game),
    state(_state),
    quit(_quit),
    top_scores(_top_scores),
    score_name_width(_score_name_width) {
    
    setlocale(LC_ALL, "");
    initscr();
    noecho();
    refresh();
    nodelay(stdscr, TRUE);
    curs_set(0);
    start_color();
    init_pair(1, COLOR_BLUE, COLOR_BLUE);
};

bool Context::IsQuitted() {
    return quit;
};

void Context::Draw() {
    
    if (quit) {
        return;
    }
    
    state->Draw(*this);
}

void Context::HandleInput() {
    
    if (quit) {
        return;
    }
    
    state->HandleInput(*this);
}
