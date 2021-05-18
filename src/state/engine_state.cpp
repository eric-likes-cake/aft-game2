#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <exception>
#include <iterator>

#include "SDL.h"
#include "pfd/pfd.h"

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
    "           \"background-color\": [226, 226, 226, 0],\n"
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
    "           \"background-color\": [226, 226, 226, 0],\n"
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
    "           \"background-color\": [226, 226, 226, 0],\n"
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
    "           \"background-color\": [226, 226, 226, 0],\n"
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
    "           \"background-color\": [226, 226, 226, 0],\n"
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
    "           \"background-color\": [226, 226, 226, 0],\n"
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
    "           \"background-color\": [226, 226, 226, 0],\n"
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
    "           \"background-color\": [226, 226, 226, 0],\n"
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
    "           \"background-color\": [226, 226, 226, 0],\n"
    "           \"menu-item-group\": \"FileSubmenu\",\n"
    "           \"position\": [10, 20],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Clear Workspace\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"LoadWorkspaceButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"background-color\": [226, 226, 226, 0],\n"
    "           \"menu-item-group\": \"FileSubmenu\",\n"
    "           \"position\": [10, 40],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Load Workspace...\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"ExportWorkspaceButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"background-color\": [226, 226, 226, 0],\n"
    "           \"menu-item-group\": \"FileSubmenu\",\n"
    "           \"position\": [10, 60],\n"
    "           \"visible\": true,\n"
    "           \"text\": \"Export Workspace...\"\n"
    "       },\n"
    "       {\n"
    "           \"key\": \"CloseSubmenuButton\",\n"
    "           \"font-face\": \"NotoSans-Regular.ttf\",\n"
    "           \"font-point\": 12,\n"
    "           \"font-color\": [0, 0, 0, 255],\n"
    "           \"background-color-hover\": [150, 150, 150, 255],\n"
    "           \"background-color\": [226, 226, 226, 0],\n"
    "           \"menu-item-group\": \"FileSubmenu\",\n"
    "           \"position\": [10, 80],\n"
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
    "           \"background-color\": [255, 255, 255, 255],\n"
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
    "           \"background-color\": [255, 255, 255, 255],\n"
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
    "           \"background-color\": [255, 255, 255, 255],\n"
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
    "           \"background-color\": [255, 255, 255, 255],\n"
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
    "           \"background-color\": [255, 255, 255, 255],\n"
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
    "           \"background-color\": [255, 255, 255, 255],\n"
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
    "           \"background-color\": [255, 255, 255, 255],\n"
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
    "           \"background-color\": [255, 255, 255, 255],\n"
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
    
    workspace.Draw();
    SDL_SetRenderDrawColor(renderer, 226, 226, 226, 200);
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
                try {
                    MenuClick();
                }
                catch (const std::exception& ex) {
                    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "An error occurred", ex.what(), State::window);
                }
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
            workspace.RecalculateGroupArea("MenuItems");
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
        menu_bg.push_back(MenuPadding(canvas.GetGroupRect("FileSubmenu")));
    }
    else if (canvas.IsWithinRect(canvas.GetLabel("CreateLabelMenuButton").GetRect())) {
        CloseMenus();
        canvas.InitializeJson(create_label_menu);
        menu_bg.push_back(MenuPadding(canvas.GetGroupRect("CreateLabelMenu")));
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
    }
    else if (canvas.IsWithinRectWide("LoadWorkspaceButton")) {
        CloseMenus();
        try {
            LoadWorkspaceFromFile();
        }
        catch (const std::exception& ex) {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "An error occurred", ex.what(), State::window);
        }
    }
    else if (canvas.IsWithinRectWide("ExportWorkspaceButton")) {
        CloseMenus();
        try {
            SaveWorkspaceToFile();
        }
        catch (const std::exception& ex) {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "An error occurred", ex.what(), State::window);
        }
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
        RepositionMenuItems();
    }
    catch (const std::invalid_argument& ex) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error Creating Label", ex.what(), State::window);
    }
}

void EngineState::RepositionMenuItems()
{
    // int y = 5;
    // for (int i = 0; i < menu_items.size(); i++) {
    //     Label2& label = workspace.GetLabel(menu_items[i]);
    //     label.GetRect().y = y;
    //     y += 38;
    // }
    workspace.RecalculateGroupArea("MenuItems");
}

void EngineState::AddWorkspaceLabelsToEditSubmenus(std::string menukey, std::string cmd_prefix)
{
    SDL_Rect rect = canvas.GetLabel(menukey).GetRect();
    SDL_Rect *rect_ptr = &rect;
    SDL_Color black = {0, 0, 0, SDL_ALPHA_OPAQUE};
    SDL_Color white = {255, 255, 255, SDL_ALPHA_OPAQUE};
    SDL_Color bg = {226, 226, 226, 0};
    SDL_Color bg2 = {150, 150, 150, SDL_ALPHA_OPAQUE};
    Canvas *canvas_ptr = &canvas;
    workspace.ForEach([canvas_ptr, menukey, cmd_prefix, rect_ptr, black, white, bg, bg2](const auto& label) {
        rect_ptr->y += 20;
        std::string key = cmd_prefix + ":" + label.GetKey();
        Label2 current(key, "NotoSans-Regular.ttf", 12, black, bg, bg2, menukey, true, *rect_ptr, label.GetKey());
        canvas_ptr->AddLabel(current);
        return true;
    });
    rect.y += 20;
    Label2 closebutton("CloseSubmenuButton", "NotoSans-Regular.ttf", 12, black, bg, bg2, menukey, true, rect, "Close Menu");
    canvas.AddLabel(closebutton);
    canvas.RecalculateGroupArea(closebutton.GetMenuItemGroup());
    SDL_Rect submenu_bg = canvas.GetGroupRect(closebutton.GetMenuItemGroup());
    menu_bg.push_back(MenuPadding(submenu_bg));
}

void EngineState::CloseMenus()
{
    menu_bg.clear();
    menu_bg.push_back({0, 0, kScreenWidth, 20});
    canvas.Clear();
    canvas.InitializeJson(menu_bar_labels);
    Draw();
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

    Label2& label = workspace.GetLabel(key);
    label.SetFont(font_face, font_point);
    label.SetFontColor(font_color);
    label.SetBackgroundColor(bg_color);
    label.SetBackgroundColorHover(bg_color_hover);
    // todo set menu item group
    label.SetText(text);

    workspace.RecalculateGroupArea("MenuItems");
}

void EngineState::LoadWorkspaceFromFile()
{
    std::vector<std::string> filters = {"JSON Files", "*.json *.txt", "All Files", "*"};
    auto flags = pfd::opt::multiselect | pfd::opt::force_path;
    auto dialog = pfd::open_file("Load workspace from JSON", ".", filters, flags);
    auto selected_file_paths = dialog.result();

    for (const auto& path: selected_file_paths) {

        std::ifstream file(path, std::ios::in);
        
        if (file.good()) {
            std::istreambuf_iterator<char> begin(file);
            std::istreambuf_iterator<char> end;
            std::string data(begin, end);
            std::cout << data << std::endl;
            workspace.InitializeJson(data);
        }
        else {
            std::cerr << "Could not open file for reading: " << path << std::endl;
        }

        file.close();
    }

}

void EngineState::SaveWorkspaceToFile()
{
    std::vector<std::string> filters = {"JSON Files", "*.json *.txt", "All Files", "*"};
    auto dialog = pfd::save_file("Export workspace to JSON", ".", filters);
    auto data = workspace.GetJson();
    auto dest_path = dialog.result();

    std::ofstream file(dest_path, std::ios::trunc | std::ios::out);

    if (!file.good()) {
        std::string error = "The file could not be saved: " + dest_path;
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "An error occurred", error.c_str(), State::window);
        file.close();
        return;
    }

    file << data;
    file.close();
}

SDL_Rect EngineState::MenuPadding(SDL_Rect rect)
{
    rect.x -= Canvas::kMenuItemBackgroundBorder;
    rect.w += Canvas::kMenuItemBackgroundBorder * 2;
    rect.h -= 20;
    return rect;
}