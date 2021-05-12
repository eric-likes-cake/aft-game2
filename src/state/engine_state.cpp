#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <exception>

#include "SDL.h"

#include "state/state_changer.h"
#include "state/engine_state.h"

#include "textentity/canvas.h"
#include "textentity/label.h"

using namespace EGC2;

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

static const char* edit_label_form = 
    "{\n"
    "    \"labels\": [\n"
    "       {\n"
    "           \"key\": \"edit-form-label-1\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [350, 210],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Edit Label\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"edit-form-label-2\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [350, 235],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Label Key:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name=key\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"menu-item-group\": \"LabelEditFormFields\",\n"
    "           \"position\": [450, 235],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"text\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name=original-key\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"position\": [450, 235],\n"
    "           \"visible\": false,\n"
    "           \"text\": \"text\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"edit-form-label-3\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [350, 260],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Font Face:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name=font-face\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"menu-item-group\": \"LabelEditFormFields\",\n"
    "           \"position\": [450, 260],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"text\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"edit-form-label-4\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [350, 285],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Font Point:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name=font-point\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"menu-item-group\": \"LabelEditFormFields\",\n"
    "           \"position\": [450, 285],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"number\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"edit-form-label-5\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [350, 310],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Font Color:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name=font-color\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"menu-item-group\": \"LabelEditFormFields\",\n"
    "           \"position\": [450, 310],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"num num num num\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"edit-form-label-6\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [350, 335],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"BG Color:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name=background-color\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"menu-item-group\": \"LabelEditFormFields\",\n"
    "           \"position\": [450, 335],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"num num num num\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"edit-form-label-7\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [350, 360],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Hovering\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"edit-form-label-7-line2\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [370, 385],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"BG Color:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name=background-color-hover\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"menu-item-group\": \"LabelEditFormFields\",\n"
    "           \"position\": [450, 385],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"num num num num\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"edit-form-label-8\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [350, 410],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Menu Group:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name=menu-item-group\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"menu-item-group\": \"LabelEditFormFields\",\n"
    "           \"position\": [450, 410],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"text\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"edit-form-label-9\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color\": [226, 226, 226, 255],\n"
    "           \"position\": [350, 435],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Text:\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"name=text\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"menu-item-group\": \"LabelEditFormFields\",\n"
    "           \"position\": [450, 435],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"text\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"EditSaveButton\",\n"
    "           \"font-face\": \"NotoSans-Bold.ttf\",\n"
    "           \"font-point\": 14,\n"
    "           \"font-color\": [255, 255, 255, 255],\n"
    "           \"background-color\": [150, 150, 150, 255],\n"
    "           \"background-color-hover\": [50, 50, 50, 255],\n"
    "           \"position\": [450, 460],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Save\"\n"
    "       }\n"
    "    ]\n"
    "}\n";

EngineState::EngineState() : workspace(renderer), ss()
{
    // CloseMenus also initialized the menu bar and sets menu bg rects
    CloseMenus();
    next_label_id = 0;
}

void EngineState::Draw()
{
    State::Clear();
    
    SDL_SetRenderDrawColor(renderer, 226, 226, 226, 0);
    for (auto it: menu_bg) {
        SDL_RenderFillRect(renderer, &it);
    }
    canvas.Draw();
    workspace.Draw();
    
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
    else if (canvas.HasLabel("EditSaveButton")) {
        if (canvas.IsWithinRect(canvas.GetLabel("EditSaveButton").GetRect())) {
            try {
                ApplyChanges();
                CloseMenus();
            }
            catch (const std::exception& ex) {
                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "An Error Occurred", ex.what(), window);
            }
        }
    }

    std::string clicked_key = canvas.GetLabelClicked();
    // std::cout << clicked_key << std::endl;
    if (clicked_key.find("DEL:") == 0) {
        CloseMenus();
        workspace.DeleteLabel(clicked_key.substr(4));
        RemoveFromUpdateDeleteMenus(clicked_key.substr(4));
    }
    else if (clicked_key.find("EDIT:") == 0) {
        CloseMenus();
        Label2 label = workspace.GetLabel(clicked_key.substr(5));
        canvas.InitializeJson(edit_label_form);
        canvas.GetLabel("name=original-key").SetText(label.GetKey());
        canvas.GetLabel("name=key").SetText(label.GetKey());
        canvas.GetLabel("name=font-face").SetText(label.GetFontName());
        canvas.GetLabel("name=font-point").SetText(std::to_string(label.GetFontSize()));

        // set the font color field
        ss.str("");
        SDL_Color color = label.GetFontColor();
        ss << (int) color.r << ' ' << (int) color.g << ' ' << (int) color.b << ' ' << (int) color.a;
        canvas.GetLabel("name=font-color").SetText(ss.str());
        ss.str("");

        // set the bg color field
        color = label.GetBackgroundColor();
        ss << (int) color.r << ' ' << (int) color.g << ' ' << (int) color.b << ' ' << (int) color.a;
        canvas.GetLabel("name=background-color").SetText(ss.str());
        ss.str("");

        // set the bg color when hovering field
        color = label.GetBackgroundColorHover();
        ss << (int) color.r << ' ' << (int) color.g << ' ' << (int) color.b << ' ' << (int) color.a;
        canvas.GetLabel("name=background-color-hover").SetText(ss.str());
        ss.str("");

        canvas.GetLabel("name=menu-item-group").SetText(label.GetMenuItemGroup());
        canvas.GetLabel("name=text").SetText(label.GetText());

        menu_bg.push_back({340, 200, 400, 300});
    }
    else if (clicked_key.find("name=") == 0) {
        canvas.StopInput();
        canvas.SetInput(clicked_key);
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

void EngineState::RemoveFromUpdateDeleteMenus(std::string key)
{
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

void EngineState::ApplyChanges()
{
    std::string original_key = canvas.GetLabel("name=original-key").GetText();
    std::string key = canvas.GetLabel("name=key").GetText();
    std::string font_face = canvas.GetLabel("name=font-face").GetText();
    int font_point;
    // read colors into these ints instead of an SDL_Color so that the values are not
    // interpreted as a char (SDLUint8)
    int r, g, b, a;
    SDL_Color font_color, bg_color, bg_color_hover;
    std::string menu_item_group = canvas.GetLabel("name=menu-item-group").GetText();
    std::string text = canvas.GetLabel("name=text").GetText();

    // read all the numbers and colors from stringstream
    ss.str("");
    ss << canvas.GetLabel("name=font-point").GetText() << std::endl;
    ss << canvas.GetLabel("name=font-color").GetText() << std::endl;
    ss << canvas.GetLabel("name=background-color").GetText() << std::endl;
    ss << canvas.GetLabel("name=background-color-hover").GetText() << std::endl;
    std::cout << ss.str() << std::endl;
    ss >> font_point;
    ss >> r >> g >> b >> a;
    font_color = { static_cast<Uint8>(r), static_cast<Uint8>(g), static_cast<Uint8>(b), static_cast<Uint8>(a)};
    ss >> r >> g >> b >> a;
    bg_color = { static_cast<Uint8>(r), static_cast<Uint8>(g), static_cast<Uint8>(b), static_cast<Uint8>(a)};
    ss >> r >> g >> b >> a;
    bg_color_hover = { static_cast<Uint8>(r), static_cast<Uint8>(g), static_cast<Uint8>(b), static_cast<Uint8>(a)};

    workspace.RenameLabel(original_key, key);
    // this sucks but oh well, i'm hoping to finish this project and feel content with it 
    // despite that this engine state is moot now that the game is working and the code is bad
    RemoveFromUpdateDeleteMenus(original_key);
    RemoveFromUpdateDeleteMenus(key);
    if (menu_item_group == "MenuItems") {
        menu_items.push_back(key);
    }
    else {
        other_labels.push_back(key);
    }

    Label2& label = workspace.GetLabel(key);
    label.SetFont(font_face, font_point);
    label.SetFontColor(font_color);
    label.SetBackgroundColor(bg_color);
    label.SetBackgroundColorHover(bg_color_hover);
    // todo set menu item group
    label.SetText(text);
}