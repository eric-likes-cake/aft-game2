#include <string>

#include "SDL.h"
#include "textentity/canvas.h"
#include "textentity/label.h"

Canvas::Canvas()
{

}

Canvas::~Canvas()
{
    for(auto& it: fonts) {
        TTF_CloseFont(it.second);
    }
}

TTF_Font *Canvas::GetManagedFont(std::string font_name, int font_point)
{
    TTF_Init();
    auto canvas_font_key = std::make_pair(font_name, font_point);
    if (fonts.count(canvas_font_key) == 0) {
        fonts[canvas_font_key] = TTF_OpenFont(font_name.c_str(), font_point);
    }
    return fonts[canvas_font_key];
}

void Canvas::AddLabel(std::string identifier, Label2 label)
{
    TTF_Init();
    TTF_SizeText(label.GetFont(), label.GetText().c_str(), &(label.GetRect().w), &(label.GetRect().h));
    labels[identifier] = label;
}

void Canvas::DeleteLabel(std::string identifier)
{
    auto label_result = labels.find(identifier);
    if (label_result != labels.end()) {
        
        SDL_FreeSurface(label_result->second.GetSurface());
        SDL_DestroyTexture(label_result->second.GetTexture());
        
        labels.erase(label_result);
    }
}

void Canvas::DrawLabels(SDL_Renderer *renderer)
{
    for (auto& it: labels) {
        auto label = it.second;
        SDL_RenderCopy(renderer, label.GetTexture(), NULL, &(label.GetRect()));
    }
}
