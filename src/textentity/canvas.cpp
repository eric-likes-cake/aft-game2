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

Canvas::Canvas(SDL_Renderer *renderer) : renderer(renderer), group_count(0), input_key("")
{
    TTF_Init();
}

Canvas::~Canvas()
{
    for (auto& it: unique_fonts) {
        TTF_CloseFont(it.second);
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

    // if the label belongs to a group, we will need the group key.
    std::string group_key = label.GetMenuItemGroup();
    // the blank group is not a real group. instead, the label is in it's own group.
    /* the group exists if it is contained in our group_id map and there is an entry
     * for the group in the canvas's group_areas (and other resources if we add more) */
    bool group_exists = group_key.length() > 0 && this->group_id.count(group_key) > 0;

    /* add new label and initialize resources. */

    int label_id = labels.size();
    this->label_id[label.GetKey()] = label_id;

    labels.push_back(label);
    deleted.push_back(false);
    textures.push_back(nullptr);

    // CreateTextureAndFont changes the label's
    // height and width. So get a copy of that result.
    CreateTextureAndFont(label_id);
    label = labels[label_id];

    int group_id = (group_exists ? this->group_id[group_key] : group_count++);
    this->group_id[group_key] = group_id;
    label_groups.push_back(group_id);

    SDL_Rect rect = label.GetRect();
    // initialize group resources if needed (currently only group areas)
    if (!group_exists) {
        group_areas.push_back(rect);
    }

    /* Done initializing resources, now figure out the group area */

    SDL_Rect& group_rect = group_areas[group_id];
    AddRectToBoundingBox(group_rect, rect);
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

void Canvas::ForEach(std::function<bool(Label2 &)> callback)
{
    for (int i = 0; i < labels.size(); i++) {
        if (!LabelGood(i)) {
            continue;
        }
        if (!callback(labels[i])) {
            break;
        }
    }
}

std::string Canvas::GetLabelClicked(int x, int y)
{
    for (const auto& it: label_id) {
        int i = it.second;
        Label2& label = labels[i];
        if (!LabelGood(i)) {
            continue;
        }
        // use the widest w to check so that hovers/clicks within
        // the empty space portion of a menu_item are still registered
        // (but only if label is in a group)
        SDL_Rect rect = label.GetRect();
        SDL_Rect group_rect = group_areas[label_groups[i]];
        rect.w = group_rect.w;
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
    SDL_DestroyTexture(textures[id]);
    labels[id] = Label2();
    deleted[id] = true;
    textures[id] = nullptr;
    label_id.erase(key);
}

void Canvas::RenameLabel(std::string key, std::string newkey)
{
    if (!HasLabel(key)) {
        throw std::invalid_argument("Failure renaming label: no such label");
    }
    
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
    for (const auto& it: label_id) {
        int i = it.second;
        Label2& label = labels[i];

        if (!LabelGood(i)) {
            continue;
        }

        // determine background area based on label rect and group rect/area
        SDL_Rect bg_rect = label.GetRect();
        bg_rect.w = group_areas[label_groups[i]].w;
        bg_rect.x = bg_rect.x - kMenuItemBackgroundBorder;
        bg_rect.w += kMenuItemBackgroundBorder * 2;

        // determine bgcolor (hover/ not hover)
        SDL_Color bgcolor = label.GetBackgroundColor();
        if (IsWithinRect(bg_rect)) {
            bgcolor = label.GetBackgroundColorHover();
        }

        // draw the background
        if (SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND) != 0) {
            std::cerr << "Error setting blend mode in Canvas::Draw(): " << SDL_GetError() << std::endl;
        }
        else if (SDL_SetRenderDrawColor(renderer, bgcolor.r, bgcolor.g, bgcolor.b, bgcolor.a) != 0) {
            std::cerr << "Error setting draw color (1) in Canvas::Draw(): " << SDL_GetError() << std::endl;
        }
        else if (SDL_RenderFillRect(renderer, &bg_rect) != 0) {
            std::cerr << "Error rendering bg_rect in Canvas::Draw(): " << SDL_GetError() << std::endl;
        }
        
        // draw a box if this is the input element
        else if (input_key == label.GetKey()) {
            if (SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE) != 0) {
                std::cerr << "Error setting draw color (2) in Canvas::Draw(): " << SDL_GetError() << std::endl;
            }
            else if (SDL_RenderDrawRect(renderer, &bg_rect) != 0) {
                std::cerr << "Error drawing rect in Canvas::Draw(): " << SDL_GetError() << std::endl;
            }
        }

        // draw the label texture (text)
        if (SDL_RenderCopy(renderer, textures[i], NULL, &label.GetRect()) != 0) {
            std::cerr << "Error setting draw color in Canvas::Draw(): " << SDL_GetError() << std::endl;
        }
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
        if (deleted[i]) continue;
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
        // skip if the key is blank somehow
        if (label.GetKey().size() == 0) {
            continue;
        }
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
    int label_id = this->label_id[key];
    if (!LabelGood(label_id)) {
        return false;
    }
    int group_id = this->label_groups[label_id];
    Label2 label = labels[label_id];
    SDL_Rect rect = label.GetRect();
    rect.w = group_areas[group_id].w;
    return label.IsVisible() && IsWithinRect(rect);
}

void Canvas::Clear()
{
    label_id.clear();
    group_id.clear();
    labels.clear();
    deleted.clear();
    for (auto& it: textures) {
        SDL_DestroyTexture(it);
    }
    textures.clear();
    label_groups.clear();
    group_areas.clear();
    group_count = 0;
    StopInput();
}

void Canvas::RecalculateGroupPositionAndDimensions(std::string group_key)
{
    if (group_id.count(group_key) == 0) {
        return;
    }

    int group_id = this->group_id[group_key];
    SDL_Rect& group_rect = group_areas[group_id];

    // first lets get a reinitialized group_rect from the first label in the group.
    for (int i = 0; i < labels.size(); i++) {
        if (group_id != this->label_groups[i]) {
            continue;
        }

        if (!LabelGood(i)) {
            continue;
        }

        group_rect = labels[i].GetRect();
        break;
    }

    SDL_Rect current = group_rect;

    // next, reposition all labels in the group
    for (int i = 0; i < labels.size(); i++) {
        if (group_id != this->label_groups[i]) {
            continue;
        }

        if (!LabelGood(i)) {
            continue;
        }

        labels[i].SetRect(current);
        // we need to get the height and width of the label
        // to update current for the next label
        CreateTextureAndFont(i);

        if (!LabelGood(i)) {
            continue;
        }

        current.y = current.y + labels[i].GetRect().h + kMenuItemBackgroundBorder;
    }

    // next we will compare the value we just got with all other rects,
    // and resize the group_rect/group_area if needed.
    for (int i = 0; i < labels.size(); i++) {
        if (group_id != this->label_groups[i]) {
            continue;
        }

        if (!LabelGood(i)) {
            continue;
        }

        /* Using the same rules as in AddLabel, determine the bounding box of the group. 
         * This will be the area of the whole group. */
        AddRectToBoundingBox(group_rect, labels[i].GetRect());
    }
}

SDL_Rect Canvas::GetGroupRect(std::string group_key)
{
    int group_id = this->group_id[group_key];
    return group_areas[group_id];
}

TTF_Font *Canvas::GetFont(std::string font_name, int font_size)
{
    std::string key = "FN:" + font_name + ";FS:" + std::to_string(font_size);
    
    if (unique_fonts.count(key) != 0) {
        return unique_fonts[key];
    }

    unique_fonts[key] = TTF_OpenFont(font_name.c_str(), font_size);
    
    if (unique_fonts[key] == nullptr) {
        std::cerr << "error loading font: " << SDL_GetError() << std::endl;
    }

    return unique_fonts[key];
}

void Canvas::CreateTextureAndFont(int i)
{
    Label2& label = labels[i];
    label.SetDirty(false);

    if (!label.IsVisible()) {
        return;
    }

    if (deleted[i]) {
        return;
    }

    // destroy any existing resources (null is ignored)
    SDL_DestroyTexture(textures[i]);
    SDL_Texture *texture = textures[i] = nullptr;

    // get the font (GetFont prints errors)
    TTF_Font *font = GetFont(label.GetFontName(), label.GetFontSize());
    
    if (font == nullptr) {
        return;
    }
    
    // determine the size of our rect based on the text
    SDL_Rect& rect = label.GetRect();
    TTF_SizeText(font, label.GetText().c_str(), &(rect.w), &(rect.h));

    // create surface needed for texture
    SDL_Surface *surface = TTF_RenderText_Blended(font, label.GetText().c_str(), label.GetFontColor());

    if (surface == nullptr) {
        std::cerr << "error creating surface: " << SDL_GetError() << std::endl;
        return;
    }

    // create texture
    texture = textures[i] = SDL_CreateTextureFromSurface(renderer, surface);
    // we don't need the surface anymore
    SDL_FreeSurface(surface);

    if (texture == nullptr) {
        std::cerr << "error creating texture: " << SDL_GetError() << std::endl;
        return;
    }

    // set the alpha of our texture
    if (SDL_SetTextureAlphaMod(texture, label.GetFontColor().a) != 0) {
        std::cerr << "error calling SDL_SetTextureAlphaMod: " << SDL_GetError() << std::endl;
    }
}

bool Canvas::LabelGood(int i)
{
    Label2& label = labels[i];

    if (deleted[i]) {
        return false;
    }

    if (!label.IsVisible()) {
        return false;
    }

    if (label.IsDirty()) {
        CreateTextureAndFont(i);
    }

    SDL_Texture *texture = textures[i];
    TTF_Font *font = GetFont(label.GetFontName(), label.GetFontSize());

    if (texture == nullptr) {
        return false;
    }
    
    if (font == nullptr) {
        return false;
    }
    
    return true;
}


void Canvas::AddRectToBoundingBox(SDL_Rect& bounding_box, SDL_Rect rect) {
    // bounding_box x and y will be the x and y of label with smallest x (upper left corner)
    bounding_box.x = std::min(rect.x, bounding_box.x);
    bounding_box.y = std::min(rect.y, bounding_box.y);
    // bounding_box width will be the greater among all labels.rect.w
    bounding_box.w = std::max(rect.w, bounding_box.w);
    // bounding_box height will be the greater of bounding_box.h or labels.rect.y + labels.rect.h
    bounding_box.h = std::max(rect.y + rect.h, bounding_box.h);
}