#include <string>
#include <optional>
#include <iostream>
#include <stdio.h>

#include "SDL.h"
#include "textentity/canvas.h"
#include "textentity/label.h"

Canvas::Canvas()
{
    TTF_Init();
}

Canvas::~Canvas()
{
    for(auto& it: fonts) {
        TTF_CloseFont(it.second);
    }
    for (auto& it: labels) {
        auto& label = it.second;
        SDL_FreeSurface(label.GetSurface());
        SDL_DestroyTexture(label.GetTexture());
    }
}

TTF_Font *Canvas::GetManagedFont(std::string font_name, int font_point)
{
    auto key = std::make_pair(font_name, font_point);
    if (fonts.count(key) == 0) {
        fonts[key] = TTF_OpenFont(font_name.c_str(), font_point);
        // store the reverse for EmitJson()
        font_info[fonts[key]] = key;
    }
    return fonts[key];
}

void Canvas::AddLabel(std::string key, Label2 label)
{
    labels[key] = label;
}

Label2 *Canvas::GetLabel(std::string key)
{
    if (labels.count(key) != 0) {
        return &labels[key];
    }
    return nullptr;
}

void Canvas::DeleteLabel(std::string key)
{
    auto label_result = labels.find(key);
    if (label_result != labels.end()) {
        
        SDL_FreeSurface(label_result->second.GetSurface());
        SDL_DestroyTexture(label_result->second.GetTexture());
        
        labels.erase(label_result);
    }
}

void Canvas::RenameLabel(std::string key, std::string newkey)
{
    labels[newkey] = labels[key];
    
    auto label_result = labels.find(key);
    if (label_result != labels.end()) {
        labels.erase(label_result);
    }
}

void Canvas::DrawLabels()
{
    for (auto& it: labels) {
        auto label = it.second;
        SDL_RenderCopy(label.GetRenderer(), label.GetTexture(), NULL, &(label.GetRect()));
    }
}

static const char *label_entry_json_format = 
    "       {\n"
    "           \"key\": \"%s\",\n"
    "           \"font-face\": \"%s\",\n"
    "           \"font-point\": %d,\n"
    "           \"font-color\": [%d, %d, %d, %d],\n"
    "           \"position\": [%d, %d],\n"
    "           \"text\": \"%s\"\n"
    "       },\n";

void Canvas::EmitJson()
{
    std::cout << "{" << std::endl;
    std::cout << "    \"labels\": [" << std::endl;
    for (auto& it: labels) {
        auto label = it.second;
        printf(
            label_entry_json_format,
            it.first.c_str(),
            // Get the font name and size from the reverse entry "font_info"
            font_info[label.GetFont()].first.c_str(), font_info[label.GetFont()].second,
            label.GetFontColor().r, label.GetFontColor().g, label.GetFontColor().b, label.GetFontColor().a,
            label.GetRect().x, label.GetRect().y,
            label.GetText().c_str()
        );
    }
    std::cout << "    ]," << std::endl;
    std::cout << "}" << std::endl;
}

void Canvas::SetInput(std::string label_key)
{
    if (labels.count(label_key) != 0) {
        input.SetFocused(true);
        input_key = label_key;
    }
}

void Canvas::HandleEvent(SDL_Event event)
{
    if (input.GetFocused()) {
        input.HandleEvent(event);
        if (labels.count(input_key) != 0) {
            labels[input_key].SetText(input.GetText());
        }
    }
}
