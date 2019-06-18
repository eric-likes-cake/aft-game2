#include <string>
#include <stack>
#include <iostream>
#include <stdio.h>
#include <sstream>
#include <algorithm>

#include "json/json.h"
#include "SDL.h"
#include "textentity/canvas.h"
#include "textentity/label.h"

static const int kMenuItemBackgroundBorder = 5;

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

void Canvas::AddMenuItem(Label2 label)
{
    std::string font_name = label.GetFontName();
    int font_size = label.GetFontSize();
    TTF_Font* font = GetFont(font_name, font_size);
    label.SetFont(font_name, font_size, font);
    // get the widest menu item width
    SDL_Rect rect = label.GetRect();
    widest_menu_item_width = std::max(rect.w, widest_menu_item_width);
    menu_items[label.GetKey()] = label;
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
    for (auto& it : labels) {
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

// repeated code is not good, removing this function would be an improvement.
Label2* Canvas::GetMenuItem(std::string key)
{
    if (menu_items.count(key) != 0) {
        return &menu_items[key];
    }
    return nullptr;
}

Label2* Canvas::GetMenuItemClicked(int x, int y)
{
    for (auto& it : menu_items) {
        auto& label = it.second;
        if (!label.GetVisible()) {
            continue;
        }
        // use the widest w to check so that hovers/clicks within
        // the empty space portion of a menu_item are still registered
        SDL_Rect& rect = label.GetRect();
        if (x < rect.x || rect.x + widest_menu_item_width < x) {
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
    if (key == newkey) {
        return;
    }

    Label2 copy = labels[key];

    auto label_result = labels.find(key);
    if (label_result != labels.end()) {
        labels.erase(label_result);
    }

    labels[newkey] = copy;
}

void Canvas::Draw()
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
    SDL_Rect menu_item_background_area = { 0, 0, 0, 0 };

    for (auto& it : menu_items) {
        auto label = it.second;
        menu_item_background_area.h = std::max(menu_item_background_area.h, label.GetRect().h);
        menu_item_background_area.w = std::max(menu_item_background_area.w, label.GetRect().w);
    }

    menu_item_background_area.w += kMenuItemBackgroundBorder * 2;
    for (auto& it : menu_items) {
        auto label = it.second;
        if (!label.GetVisible() || !label.Good()) {
            continue;
        }

        if (selected_menu_key == it.first) {
            if (SDL_SetRenderDrawColor(label.GetRenderer(), 50, 50, 50, SDL_ALPHA_OPAQUE) != 0) {
                std::cerr << "Error setting draw color in State::Draw(Context& context): " << SDL_GetError() << std::endl;
                return;
            }
        }
        else {
            if (SDL_SetRenderDrawColor(label.GetRenderer(), 150, 150, 150, SDL_ALPHA_OPAQUE) != 0) {
                std::cerr << "Error setting draw color in State::Draw(Context& context): " << SDL_GetError() << std::endl;
                return;
            }
        }

        menu_item_background_area.x = label.GetRect().x - kMenuItemBackgroundBorder;
        menu_item_background_area.y = label.GetRect().y;

        SDL_RenderFillRect(label.GetRenderer(), &menu_item_background_area);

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
    "           \"visible\": %s,\n"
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
            "true",
            label.GetText().c_str()
        );
    }
    // this code is repeated from above
    std::cout << "    ]," << std::endl;
    std::cout << "    \"menu-items\": [" << std::endl;
    for (auto& it : menu_items) {
        auto label = it.second;
        printf(
            label_entry_json_format,
            it.first.c_str(),
            // Get the font name and size from the reverse entry "font_info"
            label.GetFontName().c_str(), label.GetFontSize(),
            label.GetFontColor().r, label.GetFontColor().g, label.GetFontColor().b, label.GetFontColor().a,
            label.GetRect().x, label.GetRect().y,
            "true",
            label.GetText().c_str()
        );
    }
    std::cout << "    ]," << std::endl;
    std::cout << "}" << std::endl;
}

void Canvas::InitializeJson(std::string json, SDL_Renderer *renderer)
{

    std::string errors;
    Json::Value root;
    Json::CharReaderBuilder builder;
    Json::CharReader* reader = builder.newCharReader();
    bool success = reader->parse(json.c_str(), json.c_str() + json.size(), &root, &errors);
    delete reader;

    if (!success) {
        std::cout << "Error parsing json: " << errors << std::endl;
        return;
    }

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
            value["visible"].asBool(),
            {value["position"][0].asInt(), value["position"][1].asInt(), 0, 0},
            renderer,
            value["text"].asString(),
            nullptr,
            nullptr
        );
        AddLabel(label);
    }
    // this code is repeated from above (adding the labels)
    for (auto value : root["menu-items"]) {
        SDL_Color font_color = {
            (unsigned char)value["font-color"][0].asUInt(),
            (unsigned char)value["font-color"][1].asUInt(),
            (unsigned char)value["font-color"][2].asUInt(),
            (unsigned char)value["font-color"][3].asUInt()
        };
        Label2 label(
            value["key"].asString(),
            value["font-face"].asString(),
            value["font-point"].asInt(),
            font_color,
            nullptr,
            value["visible"].asBool(),
            { value["position"][0].asInt(), value["position"][1].asInt(), 0, 0 },
            renderer,
            value["text"].asString(),
            nullptr,
            nullptr
        );
        AddMenuItem(label);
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