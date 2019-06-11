#include <string>
#include "SDL.h"

#ifndef AFT_GAME2_LABEL_H_INCLUDED
#define AFT_GAME2_LABEL_H_INCLUDED

class Label2 {
    
    std::string font_name;
    int font_size;
    SDL_Color font_color;
    SDL_Rect rect;
    std::string text;

public:
    Label2();
    Label2(std::string font_name, int font_size, SDL_Color font_color, SDL_Rect rect, std::string text);
    std::string GetFontName();
    int GetFontSize();
    SDL_Color GetFontColor();
    SDL_Rect GetRect();
    std::string GetText();
    void SetText(std::string text);
};

#endif
