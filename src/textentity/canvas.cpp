#include <string>
#include <stack>
#include <iostream>
#include <stdio.h>
#include <sstream>
#include <algorithm>
#include <stdexcept>

#include "json/json.h"
#include "SDL.h"
#include "textentity/canvas.h"
#include "textentity/label.h"

static const int kMenuItemBackgroundBorder = 5;

Canvas::Canvas(SDL_Renderer *renderer) : renderer(renderer), widest_menu_item_width(0), input_key("")
{
    TTF_Init();
}

Canvas::~Canvas()
{
    for (auto& it: unique_fonts) {
        std::cout << it.first << std::endl;
        TTF_CloseFont(it.second);
    }
    for (auto& it: surfaces) {
        SDL_FreeSurface(it);
    }
    for (auto& it: textures) {
        SDL_DestroyTexture(it);
    }
}

void Canvas::AddLabel(Label2 label)
{
    if (label_id.count(label.GetKey()) > 0) {
        throw std::invalid_argument("label exists in canvas");
    }

    int next_id = labels.size();
    label_id[label.GetKey()] = next_id;

    labels.push_back(label);
    surfaces.push_back(nullptr);
    textures.push_back(nullptr);
    CreateSurfaceTextureAndFont(next_id);
}

void Canvas::AddMenuItem(Label2 label)
{
    if (menu_item_id.count(label.GetKey()) > 0) {
        throw std::invalid_argument("menu item exists in canvas");
    }

    int next_id = labels.size();
    menu_item_id[label.GetKey()] = next_id;

    labels.push_back(label);
    surfaces.push_back(nullptr);
    textures.push_back(nullptr);
    CreateSurfaceTextureAndFont(next_id);

    label = labels[next_id];
    SDL_Rect& rect = label.GetRect();
    widest_menu_item_width = std::max(rect.w, widest_menu_item_width);

    std::cout << "DEBUG: rect = " << rect.x << ", " << rect.y << ", " << rect.h << ", " << rect.w << std::endl; 
    std::cout << "DEBUG: widest_menu_item_width = " << widest_menu_item_width << std::endl;
}

Label2& Canvas::GetLabel(std::string key)
{
    if (label_id.count(key) == 0) {
        throw std::invalid_argument("key not present in canvas");
    }
    int id = label_id[key];
    return labels[id];
}

std::string Canvas::GetLabelClicked(int x, int y)
{
    for (auto& it : label_id) {
        int i = it.second;
        Label2& label = labels[i];

        if (!label.IsVisible()) {
            continue;
        }
        if (label.IsDirty()) {
            CreateSurfaceTextureAndFont(i);
        }
        if (!LabelGood(i)) {
            continue;
        }
        SDL_Rect& rect = label.GetRect();
        if (IsWithinRect(rect)) {
            continue;
        }
        return label.GetKey();
    }

    return "";
}

Label2& Canvas::GetMenuItem(std::string key)
{
    if (menu_item_id.count(key) == 0) {
        throw std::invalid_argument("key not present in canvas");
    }
    int id = menu_item_id[key];
    return labels[id];
}

std::string Canvas::GetMenuItemClicked(int x, int y)
{
    for (auto& it : menu_item_id) {
        int i = it.second;
        Label2& label = labels[i];

        if (!label.IsVisible()) {
            continue;
        }
        if (label.IsDirty()) {
            CreateSurfaceTextureAndFont(i);
        }
        // use the widest w to check so that hovers/clicks within
        // the empty space portion of a menu_item are still registered
        SDL_Rect rect = label.GetRect();
        rect.w = widest_menu_item_width;
        if (!IsWithinRect(rect)) {
            continue;
        }
        return label.GetKey();
    }

    return "";
}

void Canvas::DeleteLabel(std::string key)
{
    if (label_id.count(key) == 0) {
        return;
    }
    int id = label_id[key];
    SDL_FreeSurface(surfaces[id]);
    SDL_DestroyTexture(textures[id]);
    labels[id] = Label2();
    surfaces[id] = nullptr;
    textures[id] = nullptr;
    label_id.erase(key);
}

void Canvas::RenameLabel(std::string key, std::string newkey)
{
    int id = label_id[key];
    Label2 label = labels[id];

    if (key == newkey) {
        return;
    }

    if (label_id.count(newkey) > 0) {
        throw std::invalid_argument("Failure renaming label: new key exists in label_id");
    }

    label_id.erase(key);
    label_id[newkey] = id;
    labels[id] = Label2(
        newkey,
        label.GetFontName(),
        label.GetFontSize(),
        label.GetFontColor(),
        label.IsVisible(),
        label.GetRect(),
        label.GetText()
    );
}

void Canvas::Draw()
{
    for (auto& it : label_id) {
        int i = it.second;
        Label2& label = labels[i];
        if (!label.IsVisible()) {
            continue;
        }
        if (label.IsDirty()) {
            CreateSurfaceTextureAndFont(i);
        }
        if (!LabelGood(i)) {
            continue;
        }
        // render the label and text
        SDL_RenderCopy(renderer, textures[i], NULL, &(label.GetRect()));
        // if it's not the current input then we're done
        if (!input.IsFocused() || label.GetKey() != input_key) {
            continue;
        }
        // draw a cursor
        SDL_Rect rect = label.GetRect();
        int x1 = rect.x + rect.w + 1;
        int y1 = rect.y + 2;
        int x2 = x1;
        int y2 = rect.y + rect.h - 2;
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
        SDL_RenderDrawLine(renderer, x1, y1, x1, y2);
        // draw an input box
        rect.x -= 2;
        rect.y -= 2;
        rect.h += 4;
        rect.w = std::max(150, rect.w + 10);
        SDL_RenderDrawRect(renderer, &rect);
    }
    SDL_Rect menu_item_background_area = { 0, 0, 0, 0 };

    for (auto& it : menu_item_id) {
        int i = it.second;
        Label2& label = labels[i];
        menu_item_background_area.h = std::max(menu_item_background_area.h, label.GetRect().h);
        menu_item_background_area.w = std::max(menu_item_background_area.w, label.GetRect().w);
    }

    menu_item_background_area.w += kMenuItemBackgroundBorder * 2;
    for (auto& it : menu_item_id) {
        int i = it.second;
        Label2& label = labels[i];

        if (!label.IsVisible()) {
            continue;
        }

        if (label.IsDirty()) {
            CreateSurfaceTextureAndFont(i);
        }

        if (!LabelGood(i)) {
            continue;
        }

        // check if we're hovering over this menu item
        SDL_Rect rect = label.GetRect();
        rect.w = widest_menu_item_width;

        if (IsWithinRect(rect)) {
            if (SDL_SetRenderDrawColor(renderer, 50, 50, 50, SDL_ALPHA_OPAQUE) != 0) {
                std::cerr << "Error setting draw color in Canvas::Draw(): " << SDL_GetError() << std::endl;
                return;
            }
        }
        else {
            if (SDL_SetRenderDrawColor(renderer, 150, 150, 150, SDL_ALPHA_OPAQUE) != 0) {
                std::cerr << "Error setting draw color in Canvas::Draw(): " << SDL_GetError() << std::endl;
                return;
            }
        }

        menu_item_background_area.x = label.GetRect().x - kMenuItemBackgroundBorder;
        menu_item_background_area.y = label.GetRect().y;

        SDL_RenderFillRect(renderer, &menu_item_background_area);
        SDL_RenderCopy(renderer, textures[i], NULL, &(label.GetRect()));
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
    // output labels (non menu items)
    std::cout << "{" << std::endl;
    std::cout << "    \"labels\": [" << std::endl;
    for (auto& it: label_id) {
        int i = it.second;
        Label2& label = labels[i];
        printf(
            label_entry_json_format,
            label.GetKey().c_str(),
            label.GetFontName().c_str(),
            label.GetFontSize(),
            label.GetFontColor().r, label.GetFontColor().g, label.GetFontColor().b, label.GetFontColor().a,
            label.GetRect().x, label.GetRect().y,
            "true",
            label.GetText().c_str()
        );
    }
    // output menu items
    std::cout << "    ]," << std::endl;
    std::cout << "    \"menu-items\": [" << std::endl;
    for (auto& it : menu_item_id) {
        int i = it.second;
        Label2& label = labels[i];
        printf(
            label_entry_json_format,
            label.GetKey().c_str(),
            label.GetFontName().c_str(),
            label.GetFontSize(),
            label.GetFontColor().r, label.GetFontColor().g, label.GetFontColor().b, label.GetFontColor().a,
            label.GetRect().x, label.GetRect().y,
            "true",
            label.GetText().c_str()
        );
    }
    std::cout << "    ]," << std::endl;
    std::cout << "}" << std::endl;
}

void Canvas::InitializeJson(std::string json)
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

    // read labels (non menu items)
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
            value["visible"].asBool(),
            {value["position"][0].asInt(), value["position"][1].asInt(), 0, 0},
            value["text"].asString()
        );
        AddLabel(label);
    }
    // read menu items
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
            value["visible"].asBool(),
            { value["position"][0].asInt(), value["position"][1].asInt(), 0, 0 },
            value["text"].asString()
        );
        AddMenuItem(label);
    }
}

void Canvas::SetInput(std::string label_key)
{
    if (label_id.count(label_key) != 0) {
        input.SetFocused(true);
        input_key = label_key;
        input.SetText(labels[label_id[label_key]].GetText());
    }
}

void Canvas::StopInput()
{
    input_key = "";
    input.SetFocused(false);
}

void Canvas::HandleEvent(SDL_Event event)
{
    switch (event.type) {
    case SDL_MOUSEMOTION:
        mouse_x = event.motion.x;
        mouse_y = event.motion.y;
        break;
    default:
        if (input.IsFocused()) {
            input.HandleEvent(event);
            if (label_id.count(input_key) != 0) {
                labels[label_id[input_key]].SetText(input.GetText());
            }
        }
    }
}

bool Canvas::IsWithinRect(const SDL_Rect& rect)
{
    if (mouse_x < rect.x || rect.x + rect.w < mouse_x) {
        return false;
    }
    if (mouse_y < rect.y || rect.y + rect.h < mouse_y) {
        return false;
    }
    return true;
}

bool Canvas::IsWithinRectWide(std::string key)
{
    if (menu_item_id.count(key) == 0) {
        return false;
    }
    SDL_Rect rect = labels[menu_item_id[key]].GetRect();
    rect.w = widest_menu_item_width;
    return IsWithinRect(rect);
}

TTF_Font *Canvas::GetFont(std::string font_name, int font_size)
{
    std::string key = "FN:" + font_name + ";FS:" + std::to_string(font_size);
    
    if (unique_fonts.count(key) != 0) {
        return unique_fonts[key];
    }

    unique_fonts[key] = TTF_OpenFont(font_name.c_str(), font_size);
    
    if (unique_fonts[key] == nullptr) {
        std::cerr << "error loading font " << font_name << " " << font_size << std::endl;
    }

    return unique_fonts[key];
}

void Canvas::CreateSurfaceTextureAndFont(int i)
{
    Label2& label = labels[i];
    label.SetDirty(false);

    if (!label.IsVisible()) {
        return;
    }

    SDL_Surface* surface = surfaces[i];
    SDL_Texture* texture = textures[i];

    if (surface != nullptr) {
        SDL_FreeSurface(surface);
    }
    
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
    }

    SDL_Rect& rect = label.GetRect();
    TTF_Font* font = GetFont(label.GetFontName(), label.GetFontSize());
    
    if (font != nullptr) {
        TTF_SizeText(font, label.GetText().c_str(), &(rect.w), &(rect.h));
        surface = TTF_RenderText_Blended(font, label.GetText().c_str(), label.GetFontColor());
        texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_SetTextureAlphaMod(texture, label.GetFontColor().a);
    }

    surfaces[i] = surface;
    textures[i] = texture;
}

bool Canvas::LabelGood(int i)
{
    Label2& label = labels[i];

    if (label.IsDirty()) {
        return false;
    }

    SDL_Surface* surface = surfaces[i];
    SDL_Texture* texture = textures[i];
    TTF_Font* font = GetFont(label.GetFontName(), label.GetFontSize());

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
