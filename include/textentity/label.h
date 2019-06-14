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
    TTF_Font *font;
    bool visible;
    SDL_Rect rect;
    SDL_Renderer *renderer;
    std::string text;
    SDL_Surface *surface;
    SDL_Texture *texture;

public:
    Label2();
    Label2(
        std::string label_key,
        std::string font_name,
        int font_size,
        SDL_Color font_color,
        TTF_Font *font,
        bool visible,
        SDL_Rect rect,
        SDL_Renderer *renderer,
        std::string text,
        SDL_Surface *surface,
        SDL_Texture *texture
    );
    std::string GetKey();
    std::string GetFontName();
    int GetFontSize();
    SDL_Color GetFontColor();
    void SetFontColor(SDL_Color color);
    TTF_Font *GetFont();
    void SetFont(std::string, int, TTF_Font *);
    bool GetVisible();
    void SetVisible(bool);
    SDL_Rect& GetRect();
    void SetRect(SDL_Rect rect);
    SDL_Renderer *GetRenderer();
    std::string GetText();
    void SetText(std::string text);
    SDL_Surface *GetSurface();
    SDL_Texture *GetTexture();
    bool Good();

private:
    void CreateTexture();
};

#endif
