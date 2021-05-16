#include <string>
#include "SDL.h"

#include "textentity/label.h"

using namespace EGC2;

Label2::Label2()
{
    font_size = 0;
    font_color = { 0, 0, 0, 0 };
    background_color = { 0, 0, 0, 0 };
    background_color_hover = { 0, 0, 0, 0 };
    menu_item_group = "";
    visible = false;
    rect = { 0, 0, 0, 0 };
    dirty = true;
}

Label2::Label2(
    std::string label_key,
    std::string font_name,
    int font_size,
    SDL_Color font_color,
    SDL_Color background_color,
    SDL_Color background_color_hover,
    std::string menu_item_group,
    bool visible,
    SDL_Rect rect,
    std::string text
) :
    label_key(label_key),
    font_name(font_name),
    font_size(font_size),
    font_color(font_color),
    background_color(background_color),
    background_color_hover(background_color_hover),
    menu_item_group(menu_item_group),
    visible(visible),
    rect(rect),
    text(text)
{
    SetDirty(true);
}

const std::string& Label2::GetKey() const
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

SDL_Color Label2::GetBackgroundColor()
{
    return background_color;
}

SDL_Color Label2::GetBackgroundColorHover()
{
    return background_color_hover;
}

void Label2::SetBackgroundColor(SDL_Color color)
{
    background_color = color;
    SetDirty(true);
}

void Label2::SetBackgroundColorHover(SDL_Color color)
{
    background_color_hover = color;
    SetDirty(true);
}

std::string Label2::GetMenuItemGroup()
{
    return menu_item_group;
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

bool Label2::IsVisible()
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
