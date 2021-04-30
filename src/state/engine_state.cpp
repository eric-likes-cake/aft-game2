#include <iostream>
#include <string>
#include <algorithm>

#include "SDL.h"
#include "SDL_ttf.h"

#include "state/state_changer.h"
#include "state/engine_state.h"

#include "textentity/canvas.h"
#include "textentity/label.h"

static const char *menu_bar_labels = 
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"FileMenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"position\": [10, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"File\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"CreateLabelMenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"position\": [42, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Create Label / Menu Item\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"UpdateLabelMenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"position\": [196, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Update\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"DeleteLabelMenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"background-color-hover\": [255, 150, 150, 255],\n"
    "           \"position\": [250, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Delete\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"ExitButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"position\": [604, 1],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Exit\"\n"
    "       }\n"
    "    ]\n"
    "}\n";

static const char* create_label_menu =
    "{\n"
    "   \"labels\": [\n"
    "       {\n"
    "           \"key\": \"CreateLabel\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"menu-item-group\": \"CreateLabelMenu\",\n"
    "           \"position\": [42, 20],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Create Label...\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"CreateMenuItem\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"menu-item-group\": \"CreateLabelMenu\",\n"
    "           \"position\": [42, 40],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Create Menu Item...\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"CloseSubmenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"menu-item-group\": \"CreateLabelMenu\",\n"
    "           \"position\": [42, 60],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Close Menu\"\n"
    "       }\n"
    "   ]\n"
    "}\n";

static const char* file_submenu =
    "{\n"
    "   \"labels\": [\n"
    "       {\n"
    "           \"key\": \"ClearWorkspaceButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"menu-item-group\": \"FileSubmenu\",\n"
    "           \"position\": [10, 20],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Clear Workspace\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"EmitJsonButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"menu-item-group\": \"FileSubmenu\",\n"
    "           \"position\": [10, 40],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Emit JSON\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"CloseSubmenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"menu-item-group\": \"FileSubmenu\",\n"
    "           \"position\": [10, 60],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Close Menu\"\n"
    "       }\n"
    "   ]\n"
    "}\n";

EngineState::EngineState() : workspace(renderer)
{
    // CloseMenus also initialized the menu bar and sets menu bg rects
    CloseMenus();
    next_label_id = 0;
}

void EngineState::Draw()
{
    State::Clear();
    
    workspace.Draw();

    SDL_SetRenderDrawColor(renderer, 226, 226, 226, 255);
    for (auto it: menu_bg) {
        SDL_RenderFillRect(renderer, &it);
    }
    
    canvas.Draw();
    
    SDL_RenderPresent(renderer);
}

void EngineState::HandleInput()
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // inform the canvas of mouse position
        canvas.HandleEvent(event);
        workspace.HandleEvent(event);

        switch (event.type) {
        case SDL_QUIT:
            quit = true;
            break;
        case SDL_MOUSEMOTION:
            Drag(event);
            break;
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
            if (event.button.button != SDL_BUTTON_LEFT) {
                // not a left click, do nothing
            }
            else if (event.button.state == SDL_PRESSED) {
                dragged_wplabel = workspace.GetLabelClicked();
            }
            else if (event.button.state == SDL_RELEASED) {
                MenuClick();
                dragged_wplabel = "";
            }
            break;
        case SDL_KEYUP:
            switch (event.key.keysym.sym) {
            case SDLK_KP_ENTER:
            case SDLK_RETURN:
            case SDLK_TAB:
            case SDLK_RETURN2:
                workspace.StopInput();
            }
        case SDL_KEYDOWN:
            workspace.RecalculateGroupWidth("MenuItems");
        }
    }
}

void EngineState::DeleteThis()
{
    delete this;
}

void EngineState::MenuClick()
{
    if (canvas.IsWithinRect(canvas.GetLabel("FileMenuButton").GetRect())) {
        CloseMenus();
        canvas.InitializeJson(file_submenu);
        menu_bg.push_back({5, 5, 110, 80});
    }
    else if (canvas.IsWithinRect(canvas.GetLabel("CreateLabelMenuButton").GetRect())) {
        CloseMenus();
        canvas.InitializeJson(create_label_menu);
        menu_bg.push_back({37, 0, 130, 85});
    }
    else if (canvas.IsWithinRect(canvas.GetLabel("DeleteLabelMenuButton").GetRect())) {
        CloseMenus();
        AddWorkspaceLabelsToEditSubmenus("DeleteLabelMenuButton", "DEL");
    }
    else if (canvas.IsWithinRect(canvas.GetLabel("UpdateLabelMenuButton").GetRect())) {
        CloseMenus();
        AddWorkspaceLabelsToEditSubmenus("UpdateLabelMenuButton", "EDIT");
    }
    else if (canvas.IsWithinRectWide("ClearWorkspaceButton")) {
        CloseMenus();
        workspace.Clear();
        menu_items.clear();
        other_labels.clear();
    }
    else if (canvas.IsWithinRectWide("EmitJsonButton")) {
        CloseMenus();
        workspace.EmitJson();
    }
    else if (canvas.IsWithinRectWide("CloseSubmenuButton")) {
        CloseMenus();
    }
    else if (canvas.IsWithinRectWide("CreateLabel")) {
        CloseMenus();
        CreateLabel();
    }
    else if (canvas.IsWithinRectWide("CreateMenuItem")) {
        CloseMenus();
        CreateMenuItem();
    }
    else if (canvas.IsWithinRect(canvas.GetLabel("ExitButton").GetRect())) {
        CloseMenus();
        StateChanger::ChangeState("StartScreen");
        return;
    }

    std::string clicked_key = canvas.GetLabelClicked();
    // std::cout << clicked_key << std::endl;
    if (clicked_key.find("DEL:") == 0) {
        CloseMenus();
        DeleteLabel(clicked_key.substr(4));
    }
    else if (clicked_key.find("EDIT:") == 0) {
        CloseMenus();
        workspace.SetInput(clicked_key.substr(5));
    }
}

void EngineState::CreateLabel()
{
    std::string key = "new-label-" + std::to_string(++next_label_id);
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    SDL_Color transparent = {255, 255, 255, SDL_ALPHA_TRANSPARENT};
    SDL_Rect position = {100, 100, 0, 0};
    Label2 new_label(key, "NotoSans-Regular.ttf", 20, black, transparent, transparent, "", true, position, "New Label");
    try {
        workspace.AddLabel(new_label);
        other_labels.push_back(key);
    }
    catch (const std::invalid_argument& ex) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error Creating Label", ex.what(), State::window);
    }
}

void EngineState::CreateMenuItem()
{
    std::string key = "new-menu-item-" + std::to_string(++next_label_id);
    SDL_Color white = {255, 255, 255, SDL_ALPHA_OPAQUE};
    SDL_Color bg = {150, 150, 150, SDL_ALPHA_OPAQUE};
    SDL_Color bg2 = {50, 50, 50, SDL_ALPHA_OPAQUE};
    SDL_Rect position = {10, 10, 0, 0};
    Label2 new_label(key, "NotoSans-Bold.ttf", 24, white, bg, bg2, "MenuItems", true, position, "New Menu Item");
    try {
        workspace.AddLabel(new_label);
        menu_items.push_back(key);
        RepositionMenuItems();
    }
    catch (const std::invalid_argument& ex) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error Creating Label", ex.what(), State::window);
    }
}

void EngineState::RepositionMenuItems()
{
    int y = 5;
    for (int i = 0; i < menu_items.size(); i++) {
        Label2& label = workspace.GetLabel(menu_items[i]);
        label.GetRect().y = y;
        y += 38;
    }
    workspace.RecalculateGroupWidth("MenuItems");
}

void EngineState::DeleteLabel(std::string key)
{
    workspace.DeleteLabel(key);
    auto Matches = [key](std::string current){ return current == key; };
    auto result1 = std::find_if(menu_items.begin(), menu_items.end(), Matches);
    auto result2 = std::find_if(other_labels.begin(), other_labels.end(), Matches);
    if (result1 != menu_items.end()) {
        menu_items.erase(result1);
    }
    else if (result2 != other_labels.end()) {
        other_labels.erase(result2);
    }
    RepositionMenuItems();
}

void EngineState::AddWorkspaceLabelsToEditSubmenus(std::string menukey, std::string cmd_prefix)
{
    SDL_Rect rect = canvas.GetLabel(menukey).GetRect();
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    SDL_Color white = {255, 255, 255, SDL_ALPHA_OPAQUE};
    SDL_Color bg = {226, 226, 226, SDL_ALPHA_OPAQUE};
    SDL_Color bg2 = {150, 150, 150, SDL_ALPHA_OPAQUE};
    for (int i = 0; i < other_labels.size(); i++) {
        rect.y += 20;
        std::string key = cmd_prefix + ":" + other_labels[i];
        Label2 current(key, "NotoSans-Regular.ttf", 12, black, bg, bg2, menukey, true, rect, other_labels[i]);
        canvas.AddLabel(current);
    }
    for (int i = 0; i < menu_items.size(); i++) {
        rect.y += 20;
        std::string key = cmd_prefix + ":" + menu_items[i];
        Label2 current(key, "NotoSans-Regular.ttf", 12, black, bg, bg2, menukey, true, rect, menu_items[i]);
        canvas.AddLabel(current);
    }
    rect.y += 20;
    Label2 closebutton("CloseSubmenuButton", "NotoSans-Regular.ttf", 12, black, bg, bg2, menukey, true, rect, "Close Menu");
    canvas.AddLabel(closebutton);
    int count = other_labels.size() + menu_items.size() + 2;
    SDL_Rect submenu_bg = {rect.x - 5, 0, 150, count * 20};
    menu_bg.push_back(submenu_bg);
}

void EngineState::CloseMenus()
{
    menu_bg.clear();
    menu_bg.push_back({0, 0, kScreenWidth, 20});
    canvas.Clear();
    canvas.InitializeJson(menu_bar_labels);
}

void EngineState::Drag(SDL_Event event)
{
    if (dragged_wplabel.length() <= 0) {
        return;
    }
    Label2& label = workspace.GetLabel(dragged_wplabel);
    SDL_Rect& rect = label.GetRect();
    rect.x += event.motion.xrel;
    rect.y += event.motion.yrel;
}