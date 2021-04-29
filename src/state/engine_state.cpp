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
    canvas.InitializeJson(menu_bar_labels);
    next_label_id = 0;
}

void EngineState::Draw()
{
    State::Clear();
    
    workspace.Draw();
    canvas.Draw();
    
    SDL_RenderPresent(renderer);
}

void EngineState::HandleInput()
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // inform the canvas of mouse position
        canvas.HandleEvent(event);

        switch (event.type) {
        case SDL_QUIT:
            quit = true;
            break;
        case SDL_MOUSEMOTION:
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
            if (event.button.button != SDL_BUTTON_LEFT || event.button.state != SDL_RELEASED) {
                break;
            }
            MenuClick();
            break;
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
        canvas.Clear();
        canvas.InitializeJson(menu_bar_labels);
        canvas.InitializeJson(file_submenu);
    }
    else if (canvas.IsWithinRect(canvas.GetLabel("CreateLabelMenuButton").GetRect())) {
        canvas.Clear();
        canvas.InitializeJson(menu_bar_labels);
        canvas.InitializeJson(create_label_menu);
    }
    else if (canvas.IsWithinRectWide("ClearWorkspaceButton")) {
        workspace.Clear();
    }
    else if (canvas.IsWithinRectWide("EmitJsonButton")) {
        workspace.EmitJson();
    }
    else if (canvas.IsWithinRectWide("CloseSubmenuButton")) {
        canvas.Clear();
        canvas.InitializeJson(menu_bar_labels);
    }
    else if (canvas.IsWithinRectWide("CreateLabel")) {
        CreateLabel();
    }
    else if (canvas.IsWithinRectWide("CreateMenuItem")) {
        CreateMenuItem();
    }
    else if (canvas.IsWithinRect(canvas.GetLabel("ExitButton").GetRect())) {
        StateChanger::ChangeState("StartScreen");
        return;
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
    static int y = 5;
    SDL_Rect position = {10, y, 0, 0};
    y+=38;
    Label2 new_label(key, "NotoSans-Bold.ttf", 24, white, bg, bg2, "MenuItems", true, position, "New Menu Item");
    try {
        workspace.AddLabel(new_label);
    }
    catch (const std::invalid_argument& ex) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error Creating Label", ex.what(), State::window);
    }
}