#include <string>
#include <stack>
#include <iostream>
#include <stdio.h>
#include "json/json.h"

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

void Canvas::AddLabel(Label2 label)
{
    std::string font_name = label.GetFontName();
    int font_size = label.GetFontSize();
    TTF_Font *font = GetFont(font_name, font_size);
    label.SetFont(font_name, font_size, font);
    labels[label.GetKey()] = label;
}

TTF_Font *Canvas::GetFont(std::string font_name, int font_size)
{
    TTF_Font *font = nullptr;
    auto key = std::make_pair(font_name, font_size);
    
    if (fonts.count(key) != 0) {
        font = fonts[key];
    }
    else {
        font = TTF_OpenFont(font_name.c_str(), font_size);
    }
    
    if (font == nullptr) {
        std::cerr << "error loading font " << font_name << " " << font_size << std::endl;
    }
    else {
        fonts[key] = font;
    }
    
    return font;
}

Label2 *Canvas::GetLabel(std::string key)
{
    if (labels.count(key) != 0) {
        return &labels[key];
    }
    return nullptr;
}

Label2 *Canvas::GetLabelClicked(int x, int y)
{
    for (auto& it: labels) {
        auto& label = it.second;
        if (!label.GetVisible()) {
            continue;
        }
        SDL_Rect& rect = label.GetRect();
        if (x < rect.x || rect.x + rect.w < x) {
            continue;
        }
        if (y < rect.y || rect.y + rect.h < y) {
            continue;
        }
        return &label;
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
    Label2 copy = labels[key];

    auto label_result = labels.find(key);
    if (label_result != labels.end()) {
        labels.erase(label_result);
    }

    labels[newkey] = copy;
}

void Canvas::DrawLabels()
{
    for (auto& it: labels) {
        auto label = it.second;
        if (!label.GetVisible() || !label.Good()) {
            continue;
        }
        SDL_RenderCopy(label.GetRenderer(), label.GetTexture(), NULL, &(label.GetRect()));
        if (input.GetFocused() && it.first == input_key) {
            SDL_Rect& rect = label.GetRect();
            int x1 = rect.x + rect.w;
            int y1 = rect.y;
            int x2 = x1;
            int y2 = rect.y + rect.h;
            SDL_SetRenderDrawColor(label.GetRenderer(), 0, 0, 0, SDL_ALPHA_OPAQUE);
            SDL_RenderDrawLine(label.GetRenderer(), x1, y1, x1, y2);
        }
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
            label.GetFontName().c_str(), label.GetFontSize(),
            label.GetFontColor().r, label.GetFontColor().g, label.GetFontColor().b, label.GetFontColor().a,
            label.GetRect().x, label.GetRect().y,
            label.GetText().c_str()
        );
    }
    std::cout << "    ]," << std::endl;
    std::cout << "}" << std::endl;
}

void Canvas::InitializeJson(std::string json, SDL_Renderer *renderer)
{
    Json::Reader reader;
    Json::Value root;
    reader.parse(json, root);
    for(auto value : root["labels"]) {
        SDL_Color font_color = {
            (unsigned char) value["font-color"][0].asUInt(),
            (unsigned char) value["font-color"][1].asUInt(),
            (unsigned char) value["font-color"][2].asUInt(),
            (unsigned char) value["font-color"][3].asUInt()
        };
        Label2 label(
            value["key"].asString(),
            value["font-face"].asString(),
            value["font-point"].asInt(),
            font_color,
            nullptr,
            true,
            {value["position"][0].asInt(), value["position"][1].asInt(), 0, 0},
            renderer,
            value["text"].asString(),
            nullptr,
            nullptr
        );
        AddLabel(label);
    }
}

void Canvas::SetInput(std::string label_key)
{
    if (labels.count(label_key) != 0) {
        input.SetFocused(true);
        input_key = label_key;
        input.SetText(labels[label_key].GetText());
    }
}

void Canvas::StopInput()
{
    input_key = "";
    input.SetFocused(false);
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
