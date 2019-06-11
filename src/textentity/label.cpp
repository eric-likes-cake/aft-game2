#include <string>
#include "SDL.h"

#include "textentity/label.h"

Label2::Label2()
{

}

Label2::Label2(std::string font_name, int font_size, SDL_Color font_color, SDL_Rect rect, std::string text) :
    font_name(font_name),
    font_size(font_size),
    font_color(font_color),
    rect(rect),
    text(text)
{
    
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

SDL_Rect Label2::GetRect()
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
