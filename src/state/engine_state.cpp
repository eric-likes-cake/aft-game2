#include <iostream>
#include <string>
#include <array>
#include <sstream>
#include <memory.h>
#include <stdio.h>
#include <chrono>
#include <ctime>

#include "SDL.h"
#include "SDL_ttf.h"

#include "state/state_changer.h"
#include "state/engine_state.h"

#include "textentity/canvas.h"
#include "textentity/label.h"

static const char *initial_labels = 
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"BackButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [245, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Back\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"EmitJsonButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [173, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Emit JSON\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"AddMenuItemButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [74, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Add Menu Item\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"NewLabelButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [4, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"New Label\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"TrashButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [604, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Trash\"\n"
    "       }\n"
    "    ]\n"
    "}\n";

static const char *label_form_json = 
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"label-key-label\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [340, 215],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Label key:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"label-key-input\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [415, 215],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"new-label\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"label-text-label\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [340, 247],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Text:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"label-text-input\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [415, 247],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"New Label2\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"font-face-label\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [340, 275],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Font face:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"font-face-input\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [415, 275],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"NotoSans-Bold.ttf\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"font-point-label\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [340, 305],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Font point:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"font-point-input\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [415, 305],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"24\"\n"
    "       }\n"
    "    ]\n"
    "}\n";


static std::map<std::string, std::string> edit_form_next_step_map = {
    {"label-key-input", "label-text-input"},
    {"label-text-input", "font-face-input"},
    {"font-face-input", "font-point-input"},
    {"font-point-input", "font-point-input"},
};

EngineState::EngineState() : label_form(renderer), workspace(renderer)
{
    engine_buttons_visible = true;
    canvas.InitializeJson(initial_labels);
    label_form.InitializeJson(label_form_json);
    dragged_label = nullptr;
}

void EngineState::Draw()
{
    State::Clear();

    if (engine_buttons_visible) {
        SDL_Rect buttons = {0, 0, kScreenWidth, 20};
        SDL_SetRenderDrawColor(renderer, 226, 226, 226, 255);
        SDL_RenderFillRect(renderer, &buttons);
    }
    
    workspace.Draw();
    
    if (engine_buttons_visible) {
        canvas.Draw();
    }
    
    if (engine_buttons_visible && is_edit_label_mode) {
        label_form.Draw();
    }

    SDL_RenderPresent(renderer);
}

void EngineState::HandleInput()
{
    Label2 *clicked_tool = nullptr;
    Label2 *clicked_label_form = nullptr;
    Label2 *clicked_workspace = nullptr;
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {

        // event.motion coordinates are adjusted for the size of the window when resized
        if (event.type == SDL_MOUSEMOTION) {
            mouse_x = event.motion.x;
            mouse_y = event.motion.y;
        }

        // handle mouse button
        if (SDL_GetMouseState(nullptr, nullptr) & SDL_BUTTON(SDL_BUTTON_LEFT)) {
            
            clicked_tool = canvas.GetLabelClicked(mouse_x, mouse_y);
            clicked_label_form = label_form.GetLabelClicked(mouse_x, mouse_y);
            clicked_workspace = workspace.GetLabelClicked(mouse_x, mouse_y);
        }

        if (event.type == SDL_MOUSEBUTTONUP) {

            clicked_tool = canvas.GetLabelClicked(mouse_x, mouse_y);
            clicked_label_form = label_form.GetLabelClicked(mouse_x, mouse_y);
            clicked_workspace = workspace.GetLabelClicked(mouse_x, mouse_y);
            
            if (clicked_workspace != nullptr) {
                if (!is_edit_label_mode || (edit_label_key != clicked_workspace->GetKey())) {
                    edit_label_key = clicked_workspace->GetKey();
                    EditLabel(clicked_workspace->GetKey());
                }
            }
            if (dragged_label == nullptr) {
                if (clicked_label_form != nullptr) {
                    label_form.SetInput(clicked_label_form->GetKey());
                    edit_label_form_key = clicked_label_form->GetKey();
                }
                else if (clicked_tool != nullptr && clicked_tool->GetKey() == "EmitJsonButton") {
                    workspace.EmitJson();
                }
                else if (clicked_tool != nullptr && clicked_tool->GetKey() == "NewLabelButton") {
                    NewLabel();
                }
                else if (clicked_tool != nullptr && clicked_tool->GetKey() == "AddMenuItemButton") {
                    NewMenuItem();
                }
                else if (clicked_tool != nullptr && clicked_tool->GetKey() == "BackButton") {
                    StateChanger::ChangeState("StartScreen");
                    return;
                }
            }
        }

        // handles textual input
        workspace.HandleEvent(event);
        label_form.HandleEvent(event);
        canvas.HandleEvent(event);
        
        switch (event.type) {
            case SDL_QUIT:
                quit = true;
                break;
            case SDL_KEYDOWN:
                // control key shortcuts
                if ((event.key.keysym.mod & KMOD_CTRL) != 0) {
                    if (event.key.keysym.sym == SDLK_h) {
                        engine_buttons_visible = !engine_buttons_visible;
                    }
                    if (event.key.keysym.sym == SDLK_l) {
                        NewLabel();
                    }
                    if (event.key.keysym.sym == SDLK_j) {
                        workspace.EmitJson();
                    }
                }
                // apply change on enter
                switch (event.key.keysym.sym) {
                    case SDLK_RETURN:
                    case SDLK_RETURN2:
                    case SDLK_KP_ENTER:
                        ApplyLabelChange(event);
                        if (is_edit_menu_mode) {
                            Label2 *menu_item = workspace.GetMenuItem(edit_menu_key);
                            Label2 *menu_item_input = canvas.GetLabel("menu_item_input");
                            if (menu_item != nullptr && menu_item_input != nullptr) {
                                menu_item->SetText(menu_item_input->GetText());
                            }
                            menu_item_input = nullptr;
                            canvas.DeleteLabel("menu_item_input");
                            is_edit_menu_mode = false;
                        }
                        break;
                }
                break;
            case SDL_MOUSEMOTION:
                if (dragged_label != nullptr) {
                    SDL_Rect rect;
                    int label_height = 0;
                    rect = dragged_label->GetRect();
                    rect.x += event.motion.xrel;
                    rect.y += event.motion.yrel;
                    dragged_label->SetRect(rect);
                    label_height = dragged_label->GetRect().h;
                    Label2 *coordinates = canvas.GetLabel("edit-label-coordinates");
                    if (coordinates != nullptr) {
                        rect.y += rect.h;
                        coordinates->SetRect(rect);
                        std::ostringstream newtext;
                        newtext << "(" << rect.x << ", " << rect.y << ")";
                        coordinates->SetText(newtext.str());
                    }
                }
                break;
            case SDL_MOUSEBUTTONDOWN:
                dragged_label = clicked_workspace;
                break;
            case SDL_MOUSEBUTTONUP:
                if (event.button.button != SDL_BUTTON_LEFT || event.button.state != SDL_RELEASED) {
                    break;
                }
                clicked_tool = canvas.GetLabelClicked(mouse_x, mouse_y);
                if (dragged_label != nullptr && clicked_tool != nullptr && clicked_tool->GetKey() == "TrashButton") {
                    workspace.DeleteLabel(edit_label_key);
                    canvas.DeleteLabel("edit-label-coordinates");
                    is_edit_label_mode = false;
                    label_form.StopInput();
                    workspace.StopInput();
                }
                dragged_label = nullptr;
                break;
        }
    }
}

void EngineState::DeleteThis()
{
    delete this;
}

void EngineState::NewLabel()
{
    static int next_id = 1;
    SDL_Color black = {0, 0, 0, 255};
    std::ostringstream sstream;
    sstream << "new-label-" << std::to_string(next_id++);
    std::string label_key = sstream.str();
    Label2 new_label(label_key, "NotoSans-Bold.ttf", 24, black, true, {200, 200, 0, 0}, "New Label2");
    try {
        workspace.AddLabel(new_label);
    }
    catch (const std::invalid_argument& ex) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "An error occurred", ex.what(), nullptr);
        return;
    }
    EditLabel(label_key);
}

void EngineState::EditLabel(std::string label_key)
{
    canvas.StopInput();
    canvas.DeleteLabel("edit-label-coordinates");
    SDL_Color black = {0, 0, 0, 255};
    Label2 *new_label = workspace.GetLabel(label_key);
    if (new_label == nullptr) {
        std::cerr << "Error editing label: \"" << label_key << "\". No such label." << std::endl;
        return;
    }
    SDL_Rect rect = new_label->GetRect();
    rect.y += new_label->GetFontSize();
    std::string coordinate_text = "(" + std::to_string(rect.x) + ", " + std::to_string(rect.y) + ")";
    Label2 coordinates("edit-label-coordinates", "NotoSans-Regular.ttf", 12, black, true, rect, coordinate_text);
    canvas.AddLabel(coordinates);
    edit_label_form_key = "label-key-input";
    is_edit_label_mode = true;
    edit_label_key = label_key;
    label_form.GetLabel("label-key-input")->SetText(new_label->GetKey());
    label_form.GetLabel("label-text-input")->SetText(new_label->GetText());
    label_form.GetLabel("font-face-input")->SetText(new_label->GetFontName());
    label_form.GetLabel("font-point-input")->SetText(std::to_string(new_label->GetFontSize()));
    label_form.SetInput("label-key-input");
}

void EngineState::ApplyLabelChange(SDL_Event event)
{
    // nothing to do
    if (!is_edit_label_mode) {
        return;
    }
    
    // get the current step and apply changes before proceeding to the next
    
    Label2 *inputlabel = label_form.GetLabel(edit_label_form_key);
    Label2 *newlabel = workspace.GetLabel(edit_label_key);
    
    if (inputlabel == nullptr) {
        std::cerr << "Error getting inputlabel: " << edit_label_form_key << std::endl;
        return;
    }
    
    if (newlabel == nullptr) {
        std::cerr << "Error getting newlabel: " << edit_label_key << std::endl;
        return;
    }
    
    if (edit_label_form_key == "label-key-input") {
        // apply the label-key.
        try {
            workspace.RenameLabel(edit_label_key, inputlabel->GetText());
        }
        catch (const std::invalid_argument& e) {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "An error occurred", e.what(), nullptr);
            return;
        }
        // from here on, we must edit the label with its new key.
        edit_label_key = inputlabel->GetText();
        newlabel = workspace.GetLabel(inputlabel->GetText());
    }

    else if (edit_label_form_key == "label-text-input") {
        newlabel->SetText(inputlabel->GetText());
    }
    
    else if (edit_label_form_key == "font-face-input") {
        newlabel->SetFont(inputlabel->GetText(), newlabel->GetFontSize());
        printf("Font name: %s Font point: %d\n", newlabel->GetFontName().c_str(), newlabel->GetFontSize());
    }
    
    else if (edit_label_form_key == "font-point-input") {
        // apply font point
        std::string entry = inputlabel->GetText();
        size_t failpos;
        int fontsize = std::stoi(entry, &failpos);
        if (failpos == 0) {
            std::cerr << "Error parsing font size input: " << entry << ". numbers ONLY!" << std::endl;
            fontsize = newlabel->GetFontSize();
        }
        newlabel->SetFont(newlabel->GetFontName(), fontsize);
        // stop editing and return
        canvas.DeleteLabel("edit-label-coordinates");
        is_edit_label_mode = false;
        label_form.StopInput();
        workspace.StopInput();
        printf("Font name: %s Font point: %d\n", newlabel->GetFontName().c_str(), newlabel->GetFontSize());
        return;
    }
    
    // proceed to the next step and enable input

    if (edit_form_next_step_map.count(edit_label_form_key) == 0) {
        return;
    }
    edit_label_form_key = edit_form_next_step_map[edit_label_form_key];
    
    if (edit_label_form_key == "label-text-input") {
        workspace.SetInput(edit_label_key);
        label_form.SetInput("label-text-input");
        return;
    }
    
    if (edit_label_form_key == "font-face-input") {
        workspace.StopInput();
        label_form.SetInput("font-face-input");
        return;
    }
    
    if (edit_label_form_key == "font-point-input") {
        label_form.SetInput("font-point-input");
        return;
    }
}

void EngineState::NewMenuItem()
{
    static int next_id = 1;
    static int next_row = 5;
    SDL_Color white = { 255, 255, 255, SDL_ALPHA_OPAQUE };
    std::ostringstream sstream;
    sstream << "new-menu-item-" << std::to_string(next_id++);
    Label2 menu_item(sstream.str(), "NotoSans-Bold.ttf", 24, white, true, { 10, next_row, 0, 0 }, "New Menu2 Item");
    next_row += 38;
    workspace.AddMenuItem(menu_item);
    EditMenuItem(sstream.str());
}

void EngineState::EditMenuItem(std::string label_key)
{
    canvas.StopInput();
    canvas.DeleteLabel("menu_item_input");
    SDL_Color black = { 0, 0, 0, 255 };
    Label2 input("menu_item_input", "NotoSans-Regular.ttf", 12, black, true, { 200, 200, 0, 0 }, "New Menu2 Item");
    canvas.AddLabel(input);
    canvas.SetInput("menu_item_input");
    edit_menu_key = label_key;
    is_edit_menu_mode = true;
}