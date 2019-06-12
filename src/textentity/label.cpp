#include <string>
#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/label.h"

Label2::Label2()
{

}

Label2::Label2(TTF_Font *font, SDL_Color font_color, SDL_Rect rect, std::string text, SDL_Renderer *renderer) :
    font(font),
    font_color(font_color),
    rect(rect),
    text(text)
{
    surface = TTF_RenderText_Blended(font, text.c_str(), font_color);
    texture = SDL_CreateTextureFromSurface(renderer, surface);
}

TTF_Font *Label2::GetFont() {
    return font;
}

SDL_Color Label2::GetFontColor()
{
    return font_color;
}

SDL_Rect& Label2::GetRect()
{
    return rect;
}

std::string Label2::GetText()
{
    return text;
}

void Label2::SetText(std::string text)
{
    this->text = text;
}

SDL_Surface *Label2::GetSurface()
{
    return surface;
}

SDL_Texture *Label2::GetTexture()
{
    return texture;
}
