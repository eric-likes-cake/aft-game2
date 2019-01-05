#include <vector>
#include <string>
#include "game.h"

#ifndef STATE_H_INCLUDED
#define STATE_H_INCLUDED

// forward declaration for state to use context
class Context;

using MenuItems = std::vector<std::string>;

class State {
protected:
    MenuItems menu_items;
    MenuItems::iterator selected_menu;
    void MenuUp();
    void MenuDown();
public:
    virtual void Draw(Context& context) = 0;
    virtual void HandleInput(Context& context) = 0;
};

#endif
