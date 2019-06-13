#include <string>
#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/label.h"

Label2::Label2()
{
    font = nullptr;
    renderer = nullptr;
    surface = nullptr;
    visible = true;
    texture = nullptr;
}

Label2::Label2(TTF_Font *font, SDL_Renderer *renderer, SDL_Color font_color, SDL_Rect rect, std::string text) :
    font(font),
    renderer(renderer),
    font_color(font_color),
    rect(rect),
    text(text)
{
    surface = nullptr;
    texture = nullptr;
    visible = true;
    CreateTexture();
}

TTF_Font *Label2::GetFont()
{
    return font;
}

SDL_Renderer *Label2::GetRenderer()
{
    return renderer;
}

SDL_Color Label2::GetFontColor()
{
    return font_color;
}

void Label2::SetFontColor(SDL_Color color)
{
    font_color = color;
    CreateTexture();
}

SDL_Rect& Label2::GetRect()
{
    return rect;
}

void Label2::SetRect(SDL_Rect rect)
{
    this->rect = rect;
    CreateTexture();
}

bool Label2::GetVisible()
{
    return visible;
}

void Label2::SetVisible(bool visible)
{
    this->visible = visible;
}

std::string Label2::GetText()
{
    return text;
}

void Label2::SetText(std::string text)
{
    this->text = text;
    CreateTexture();
}

SDL_Surface *Label2::GetSurface()
{
    return surface;
}

SDL_Texture *Label2::GetTexture()
{
    return texture;
}

void Label2::CreateTexture()
{
    if (surface != nullptr) {
        SDL_FreeSurface(surface);
    }
    
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
    }
    
    if (font != nullptr) {
        TTF_SizeText(font, text.c_str(), &(rect.w), &(rect.h));
        surface = TTF_RenderText_Blended(font, text.c_str(), font_color);
        texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_SetTextureAlphaMod(texture, font_color.a);
    }
}
