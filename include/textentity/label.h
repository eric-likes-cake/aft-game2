#include <string>
#include "SDL.h"
#include "SDL_ttf.h"

#ifndef AFT_GAME2_LABEL_H_INCLUDED
#define AFT_GAME2_LABEL_H_INCLUDED

class Label2 {
    
    TTF_Font *font;
    SDL_Renderer *renderer;
    SDL_Color font_color;
    SDL_Rect rect;
    bool visible;
    std::string text;
    SDL_Surface *surface;
    SDL_Texture *texture;

public:
    Label2();
    Label2(TTF_Font *font, SDL_Renderer *renderer, SDL_Color font_color, SDL_Rect rect, std::string text);
    TTF_Font *GetFont();
    SDL_Renderer *GetRenderer();
    SDL_Color GetFontColor();
    void SetFontColor(SDL_Color color);
    SDL_Rect& GetRect();
    void SetRect(SDL_Rect rect);
    bool GetVisible();
    void SetVisible(bool);
    std::string GetText();
    void SetText(std::string text);
    SDL_Surface *GetSurface();
    SDL_Texture *GetTexture();

private:
    void CreateTexture();
};

#endif
