#include <string>
#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/label.h"

Label2::Label2()
{
    font = nullptr;
    font_size = 0;
    font_color = { 0, 0, 0, 0 };
    visible = false;
    rect = { 0, 0, 0, 0 };
    renderer = nullptr;
    surface = nullptr;
    texture = nullptr;
}

Label2::Label2(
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
) :
    label_key(label_key),
    font_name(font_name),
    font_size(font_size),
    font_color(font_color),
    font(font),
    visible(visible),
    rect(rect),
    renderer(renderer),
    text(text),
    surface(surface),
    texture(texture)
{
    CreateTexture();
}

std::string Label2::GetKey()
{
    return label_key;
}

std::string Label2::GetFontName()
{
    return font_name;
}

int Label2::GetFontSize()
{
    return font_size;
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

TTF_Font *Label2::GetFont()
{
    return font;
}

void Label2::SetFont(std::string font_name, int font_size, TTF_Font *font)
{
    this->font_name = font_name;
    this->font_size = font_size;
    this->font = font;
    CreateTexture();
}

bool Label2::GetVisible()
{
    return visible;
}

void Label2::SetVisible(bool visible)
{
    this->visible = visible;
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

SDL_Renderer *Label2::GetRenderer()
{
    return renderer;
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

bool Label2::Good()
{
    if (surface == nullptr) {
        return false;
    }
    
    if (texture == nullptr) {
        return false;
    }
    
    if (font == nullptr) {
        return false;
    }
    
    return true;
}
