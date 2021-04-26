#include <string>
#include "SDL.h"
#include "SDL_ttf.h"

#ifndef AFT_GAME2_LABEL_H_INCLUDED
#define AFT_GAME2_LABEL_H_INCLUDED

class Label2 {
    
    std::string label_key;
    std::string font_name;
    int font_size;
    SDL_Color font_color;
    bool visible;
    SDL_Rect rect;
    std::string text;
    bool dirty;

public:
    Label2();
    Label2(
        std::string label_key,
        std::string font_name,
        int font_size,
        SDL_Color font_color,
        bool visible,
        SDL_Rect rect,
        std::string text
    );
    std::string GetKey();
    std::string GetFontName();
    int GetFontSize();
    SDL_Color GetFontColor();
    void SetFontColor(SDL_Color color);
    void SetFont(std::string, int);
    bool GetVisible();
    void SetVisible(bool);
    SDL_Rect& GetRect();
    void SetRect(SDL_Rect rect);
    std::string GetText();
    void SetText(std::string text);
    bool IsDirty();
    void SetDirty(bool);
};

#endif
