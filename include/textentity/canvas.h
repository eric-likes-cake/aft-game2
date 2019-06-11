#include <vector>
#include <map>
#include <string>

#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/label.h"

#ifndef AFT_GAME2_CANVAS_INCLUDED
#define AFT_GAME2_CANVAS_INCLUDED

class Canvas {
    
    // todo
    // std::vector<Menu> menus; // contains labels
    std::map<std::string, Label2> labels;
    // std::map<std::string, std::map<int, TTF_Font>> fonts;
    
public:
    Canvas();
    void AddLabel(std::string identifier, Label2 label);
    void DeleteLabel(std::string identifier);
};

#endif
