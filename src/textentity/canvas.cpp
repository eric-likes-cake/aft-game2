#include <string>
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <sstream>

#include "json/json.h"
#include "SDL.h"
#include "SDL_ttf.h"
#include "textentity/canvas.h"
#include "textentity/label.h"

using namespace EGC2;

static const int kMenuItemBackgroundBorder = 5;

Canvas::Canvas(SDL_Renderer *renderer) : renderer(renderer), input_key("")
{
    TTF_Init();
}

Canvas::~Canvas()
{
    for (auto& it: unique_fonts) {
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
    if (HasLabel(label.GetKey())) {
        throw std::invalid_argument("label exists in canvas");
    }

    // add new label and initialize resources
    int next_id = labels.size();
    label_id[label.GetKey()] = next_id;

    labels.push_back(label);
    surfaces.push_back(nullptr);
    textures.push_back(nullptr);
    CreateSurfaceTextureAndFont(next_id);
    // after we create the surface and stuff, rect is overwritten.
    // get the label with new information
    label = labels[next_id];

    // if there is a group defined, then add that too
    if (label.GetMenuItemGroup().length() == 0) {
        return;
    }    

    // menu group (str)  ->  index into group areas  ->  the label's group area
    // initialize if this is the first label of this group
    if (group_id.count(label.GetMenuItemGroup()) == 0) {
        group_id[label.GetMenuItemGroup()] = group_id.size();
        SDL_Rect init = {0, 0, 0, 0};
        group_area.push_back(init);
    }

    // if this is the widest and tallest rect in the group,
    // use it as the group rect
    int id = group_id[label.GetMenuItemGroup()];
    SDL_Rect& group_rect = group_area[id];
    SDL_Rect rect = label.GetRect();
    group_rect.w = std::max(rect.w, group_rect.w);
    group_rect.h = std::max(rect.h, group_rect.h);
}

bool Canvas::HasLabel(std::string key)
{
    return label_id.count(key) > 0;
}

Label2& Canvas::GetLabel(std::string key)
{
    if (!HasLabel(key)) {
        throw std::invalid_argument("key not present in canvas");
    }
    int id = label_id[key];
    return labels[id];
}

void Canvas::ForEach(std::function<bool(const Label2 &)> callback)
{
    for (const auto& label: labels) {
        if (!callback(label)) {
            break;
        }
    }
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
        // use the widest w to check so that hovers/clicks within
        // the empty space portion of a menu_item are still registered
        // (but only if label is in a group)
        SDL_Rect rect = label.GetRect();
        if (label.GetMenuItemGroup().length() > 0) {
            SDL_Rect group_rect = group_area[group_id[label.GetMenuItemGroup()]];
            rect.w = group_rect.w;
            rect.h = group_rect.h;
        }
        if (!IsWithinRect(rect)) {
            continue;
        }
        return label.GetKey();
    }

    return "";
}

std::string Canvas::GetLabelClicked()
{
    return GetLabelClicked(mouse_x, mouse_y);
}

void Canvas::DeleteLabel(std::string key)
{
    if (!HasLabel(key)) {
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

    if (HasLabel(newkey)) {
        throw std::invalid_argument("Failure renaming label: new key exists in label_id");
    }

    label_id.erase(key);
    label_id[newkey] = id;
    labels[id] = Label2(
        newkey,
        label.GetFontName(),
        label.GetFontSize(),
        label.GetFontColor(),
        label.GetBackgroundColor(),
        label.GetBackgroundColorHover(),
        label.GetMenuItemGroup(),
        label.IsVisible(),
        label.GetRect(),
        label.GetText()
    );
}

void Canvas::Draw()
{
    for (auto& it: label_id) {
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

        // determine background area based on label rect and group rect/area
        SDL_Rect rect = label.GetRect();
        if (label.GetMenuItemGroup().length() > 0) {
            int gid = group_id[label.GetMenuItemGroup()];
            rect.h = group_area[gid].h;
            rect.w = group_area[gid].w;
        }
        rect.x = label.GetRect().x - kMenuItemBackgroundBorder;
        rect.w += kMenuItemBackgroundBorder * 2;

        // determine bgcolor (hover/ not hover)
        SDL_Color bgcolor = label.GetBackgroundColor();
        if (IsWithinRect(rect)) {
            bgcolor = label.GetBackgroundColorHover();
        }

        // draw the background
        if (SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND) != 0) {
            std::cerr << "Error setting blend mode in Canvas::Draw(): " << SDL_GetError() << std::endl;
        }
        if (SDL_SetRenderDrawColor(renderer, bgcolor.r, bgcolor.g, bgcolor.b, bgcolor.a) != 0) {
            std::cerr << "Error setting draw color in Canvas::Draw(): " << SDL_GetError() << std::endl;
            return;
        }
        SDL_RenderFillRect(renderer, &rect);
        
        // draw a box if this is the input element
        if (input_key != label.GetKey()) {
            // do nothing if this is not the input key
        }
        else if (SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE) != 0) {
            std::cerr << "Error setting draw color in Canvas::Draw(): " << SDL_GetError() << std::endl;
            return;
        }
        else {
            SDL_RenderDrawRect(renderer, &rect);
        }

        // draw the label texture (text)
        SDL_RenderCopy(renderer, textures[i], NULL, &(label.GetRect()));
    }
}

std::string Canvas::GetJson()
{
    // output stream to pass to the stream writer
    std::ostringstream output;
    // builder for json stream writer
    Json::StreamWriterBuilder wb;
    wb["indentation"] = "";
    // the root json value
    Json::Value json;
    // label entries
    Json::Value entries;

    for (int i = 0; i < labels.size(); i++) {
        Label2& label = labels[i];
        entries[i]["key"] = label.GetKey();
        entries[i]["font-face"] = label.GetFontName();
        entries[i]["font-point"] = label.GetFontSize();
        entries[i]["font-color"][0] = label.GetFontColor().r;
        entries[i]["font-color"][1] = label.GetFontColor().g;
        entries[i]["font-color"][2] = label.GetFontColor().b;
        entries[i]["font-color"][3] = label.GetFontColor().a;
        entries[i]["background-color"][0] = label.GetBackgroundColor().r;
        entries[i]["background-color"][1] = label.GetBackgroundColor().g;
        entries[i]["background-color"][2] = label.GetBackgroundColor().b;
        entries[i]["background-color"][3] = label.GetBackgroundColor().a;
        entries[i]["background-color-hover"][0] = label.GetBackgroundColorHover().r;
        entries[i]["background-color-hover"][1] = label.GetBackgroundColorHover().g;
        entries[i]["background-color-hover"][2] = label.GetBackgroundColorHover().b;
        entries[i]["background-color-hover"][3] = label.GetBackgroundColorHover().a;
        entries[i]["menu-item-group"] = label.GetMenuItemGroup();
        entries[i]["position"][0] = label.GetRect().x;
        entries[i]["position"][1] = label.GetRect().y;
        entries[i]["visible"] = true;
        entries[i]["text"] = label.GetText();
    }
    
    json["labels"] = entries;

    // create a writer, and use it to write to the output string stream
    // then return the final result.
    std::unique_ptr<Json::StreamWriter> writer(wb.newStreamWriter());
    writer->write(json, &output);
    return output.str();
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

    // read labels
    for(auto value : root["labels"]) {
        SDL_Color font_color = {
            (unsigned char) value["font-color"][0].asUInt(),
            (unsigned char) value["font-color"][1].asUInt(),
            (unsigned char) value["font-color"][2].asUInt(),
            (unsigned char) value["font-color"][3].asUInt()
        };
        SDL_Color background_color = { 255, 255, 255, SDL_ALPHA_TRANSPARENT };
        if (value["background-color"].type() == Json::arrayValue) {
            background_color.r = (unsigned char) value["background-color"][0].asUInt();
            background_color.g = (unsigned char) value["background-color"][1].asUInt();
            background_color.b = (unsigned char) value["background-color"][2].asUInt();
            background_color.a = (unsigned char) value["background-color"][3].asUInt();
        }
        SDL_Color background_color_hover = background_color;
        if (value["background-color-hover"].type() == Json::arrayValue) {
            background_color_hover.r = (unsigned char) value["background-color-hover"][0].asUInt();
            background_color_hover.g = (unsigned char) value["background-color-hover"][1].asUInt();
            background_color_hover.b = (unsigned char) value["background-color-hover"][2].asUInt();
            background_color_hover.a = (unsigned char) value["background-color-hover"][3].asUInt();
        }
        Label2 label(
            value["key"].asString(),
            value["font-face"].asString(),
            value["font-point"].asInt(),
            font_color,
            background_color,
            background_color_hover,
            value["menu-item-group"].asString(),
            value["visible"].asBool(),
            {value["position"][0].asInt(), value["position"][1].asInt(), 0, 0},
            value["text"].asString()
        );
        AddLabel(label);
    }
}

void Canvas::SetInput(std::string label_key)
{
    if (HasLabel(label_key)) {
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
        if (input.IsFocused() && HasLabel(input_key)) {
            input.HandleEvent(event);
            labels[label_id[input_key]].SetText(input.GetText());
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
    if (!HasLabel(key)) {
        return false;
    }
    Label2 label = labels[label_id[key]];
    SDL_Rect rect = label.GetRect();
    if (label.GetMenuItemGroup().length() > 0) {
        SDL_Rect group_rect = group_area[group_id[key]];
        rect.h = group_rect.h;
        rect.w = group_rect.w;
    }
    return label.IsVisible() && IsWithinRect(rect);
}

void Canvas::Clear()
{
    label_id.clear();
    group_id.clear();
    labels.clear();
    for (auto& it: surfaces) {
        SDL_FreeSurface(it);
    }
    surfaces.clear();
    for (auto& it: textures) {
        SDL_DestroyTexture(it);
    }
    textures.clear();
    group_area.clear();
    StopInput();
}

void Canvas::RecalculateGroupWidth(std::string group_key)
{
    if (group_id.count(group_key) == 0) {
        return;
    }
    int id = group_id[group_key];
    SDL_Rect& group_rect = group_area[id];
    group_rect.h = 0;
    group_rect.w = 0;
    for (auto& it: labels) {
        if (it.GetMenuItemGroup() != group_key) {
            continue;
        }
        group_rect.w = std::max(it.GetRect().w, group_rect.w);
        group_rect.h = std::max(it.GetRect().h, group_rect.h);
    }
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
