#include <vector>
#include <map>
#include <unordered_map>
#include <string>

#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/label.h"

#ifndef AFT_GAME2_CANVAS_INCLUDED
#define AFT_GAME2_CANVAS_INCLUDED

class Canvas {
    
    std::unordered_map<std::string, Label2> labels;
    std::map<std::pair<std::string, int>, TTF_Font*> fonts;
    
public:
    Canvas();
    ~Canvas();
    TTF_Font *GetManagedFont(std::string font_name, int font_point);
    void AddLabel(std::string identifier, Label2 label);
    void DeleteLabel(std::string identifier);
    void DrawLabels(SDL_Renderer *renderer);
};

#endif
