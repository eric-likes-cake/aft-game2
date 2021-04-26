#include <string>
#include "SDL.h"
#include "SDL_ttf.h"

#include "textentity/label.h"

Label2::Label2()
{
    font_size = 0;
    font_color = { 0, 0, 0, 0 };
    visible = false;
    rect = { 0, 0, 0, 0 };
    dirty = true;
}

Label2::Label2(
    std::string label_key,
    std::string font_name,
    int font_size,
    SDL_Color font_color,
    bool visible,
    SDL_Rect rect,
    std::string text
) :
    label_key(label_key),
    font_name(font_name),
    font_size(font_size),
    font_color(font_color),
    visible(visible),
    rect(rect),
    text(text)
{
    SetDirty(true);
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
    SetDirty(true);
}

void Label2::SetFont(std::string font_name, int font_size)
{
    this->font_name = font_name;
    this->font_size = font_size;
    SetDirty(true);
}

bool Label2::GetVisible()
{
    return visible;
}

void Label2::SetVisible(bool visible)
{
    this->visible = visible;
    SetDirty(true);
}

SDL_Rect& Label2::GetRect()
{
    return rect;
}

void Label2::SetRect(SDL_Rect rect)
{
    this->rect = rect;
    SetDirty(true);
}

std::string Label2::GetText()
{
    return text;
}

void Label2::SetText(std::string text)
{
    this->text = text;
    SetDirty(true);
}

bool Label2::IsDirty()
{
    return dirty;
}

void Label2::SetDirty(bool dirty)
{
    this->dirty = dirty;
}
